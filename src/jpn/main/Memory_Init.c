/* Loader of overlays and files. Its state is defined here, because the original loads the address
 * twice in three functions. mwccarm 2.0 does that only in the file that defines the variable. */
#include <nitro/fs.h>
#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/os_irq.h>
#include <runtime/string.h>

#include "../game/scene.h"

MemoryState gMemoryState = {0};

/* An entry of the overlay table. */
typedef struct {
    int id, disableDma;
} OverlayInfo;
typedef struct {
    int disableDma, pad4;
} OverlayDma;
/* FsFile of game/file_system.h, which cannot be included here. */
typedef struct FsFile {
    char pad00[0x24];
    int start, end;                     /* 0x24: of the file in the cartridge */
    int position;
    char pad30[0x18];
} File;
/* In a path the marker stands for the letter of a language. */
typedef struct {
    char *marker;                       /* "#" */
    char *japanese;                     /* "j" */
    char *english;                      /* "e", tried when a file has no other version */
} LanguagePaths;

#define IRQ_IPC_RECEIVE 0x40000         /* the interrupt of the FIFO from the other processor */
/* A compressed file starts with a word whose upper 24 bits are the unpacked size. */
#define UNPACKED_SIZE(header) ((unsigned)(header) >> 8)

extern LanguagePaths gLanguagePathMarker;
extern char *gLanguagePathLetters[6];          /* the letters, by gSave.language */
extern OverlayInfo gOverlayTable_Id[];
extern OverlayDma gOverlayTable_DisableDma[];      /* the same table from its second word */
extern char gLzPathMarker[];            /* ".LZ", in the name of a compressed file */
extern void *NNS_FndCreateExpHeapEx(void *address, unsigned int len, unsigned short flags);
extern void *OS_AllocFromArenaLo(unsigned int idx, unsigned int size,
        unsigned int alignment);
extern unsigned int OS_GetArenaLo(unsigned int idx);
extern unsigned int OS_GetArenaHi(unsigned int idx);
extern int FS_TryLoadTable(void *buffer, int size);
extern int FS_UnloadOverlay(int target, int id);
extern int FS_SetDefaultDMA(int channel);
extern int File_Read(File *file, void *dst, int length);
extern int Overlay_LoadAndStart(int id);
struct FndHeapHead;
extern unsigned Heap_GetLargestAlignedSpace(struct FndHeapHead *heap, int alignment); /* largest
                                                                                  * free block */
extern int Compression_UnpackLzChunk(Unpacker *unpacker, void *src, int length);
extern void Compression_InitLzUnpacker(Unpacker *unpacker, void *dst, int *header);
extern void DC_StoreAll(void);
extern void func_020067dc(void);
int String_GetLength(const char *s);
int String_Find(const char *text, const char *pattern);

/* Makes the heap of the free main memory and loads the file table of the cartridge. */
void Memory_Init(void) {
    MemoryState *memory = &gMemoryState;
    int low, high, size, tableSize;

    Fill32(0, memory, sizeof(MemoryState));
    gMemoryState.secondId = -1;
    gMemoryState.loadedId = -1;
    low = OS_GetArenaLo(0);
    high = OS_GetArenaHi(0);
    size = (high & ~3) - ((low + 3) & ~3);
    gMemoryState.heap = NNS_FndCreateExpHeapEx(OS_AllocFromArenaLo(0, size, 4), size, 0);
    OS_EnableIrqMask(IRQ_IPC_RECEIVE);
    tableSize = FS_TryLoadTable(0, 0);
    FS_TryLoadTable(Task_PostLocked(tableSize, 4, 4), tableSize);
}

/* Loads the overlay of a table entry and starts it. */
int Overlay_Load(int index) {
    if (gOverlayTable_DisableDma[index].disableDma == 1) {
        FS_SetDefaultDMA(-1);
    } else {
        FS_SetDefaultDMA(2);
    }
    return Overlay_LoadAndStart(gOverlayTable_Id[index].id);
}

/* Replaces the loaded overlays by the requested ones. */
void Overlay_LoadRequested(void) {
    MemoryState *memory = &gMemoryState;
    int firstId = memory->loadedId;
    int secondId = memory->secondId;
    int first = memory->requested;
    int second = memory->requestedSecond;
    int loaded = memory->loaded;
    int failed;

    if (loaded) {
        FS_UnloadOverlay(0, firstId);
        if (secondId != -1) {
            FS_UnloadOverlay(0, secondId);
        }
        memory->loaded = 0;
    }
    failed = Overlay_Load(first) == 0;
    if (second != -1) {
        failed |= Overlay_Load(second) == 0;
    }
    DC_StoreAll();
    if (failed) {
        return;
    }
    memory->loaded = 1;
    memory->loadedId = gOverlayTable_Id[first].id;
    if (second != -1) {
        memory->secondId = gOverlayTable_Id[second].id;
    } else {
        memory->secondId = -1;
    }
    func_020067dc();
}

/* Whether the file exists. */
int File_Exists(const char *path) {
    File file;
    int opened;

    FS_InitFile(&file);
    opened = FS_OpenFile(&file, path);
    if (opened != 0) {
        FS_CloseFile(&file);
    }
    return opened;
}

/* Opens the file in the player's language, or in English if there is none. name takes the
 * changed path. Returns the path of the opened file, or null. */
const char *File_OpenForLanguage(File *file, const char *path, char *name) {
    int markerAt = String_Find(path, gLanguagePathMarker.marker);
    int result;

    if (markerAt != -1) {
        strcpy(name, path);
        path = name;
        name[markerAt] = *gLanguagePathLetters[gSave.language];
    }
    FS_InitFile(file);
    result = FS_OpenFile(file, path);
    if (result == 0 && markerAt != -1) {
        name[markerAt] = *gLanguagePathMarker.english;
        result = FS_OpenFile(file, path);
    }
    if (result == 0) {
        path = 0;
    }
    return path;
}

/* Loads the file into a new block, unpacked. */
void *File_Load(const char *path, int alignment, int group) {
    File file;
    char name[0x100];
    Unpacker unpacker;
    int header;
    void *dst;
    int compressed;

    compressed = String_Find(File_OpenForLanguage(&file, path, name), gLzPathMarker) != -1;
    if (compressed) {
        int size = file.end - file.start;
        int offset = sizeof(header);
        int available;

        File_Read(&file, &header, offset);
        DC_StoreRange(&header, offset);
        dst = Task_PostLocked(UNPACKED_SIZE(header), alignment, group);
        available = Heap_GetLargestAlignedSpace(gMemoryState.heap, offset);
        if (available >= size) {
            void *buffer = Task_PostLocked(size, alignment, group);
            FS_SeekFile(&file, 0, 0);
            File_Read(&file, buffer, size);
            FS_CloseFile(&file);
            MI_UncompressLZ8(buffer, dst);
            Task_InvokeLocked(buffer);
        } else {
            void *buffer;
            int n;
            /* Unpack in chunks when the whole file will not fit. */
            int limit = (unsigned)available > (unsigned)size - 4 ? size - 4 : available;

            buffer = Task_PostLocked(limit, alignment, group);
            Compression_InitLzUnpacker(&unpacker, dst, &header);
            for (; offset < size; offset += n) {
                n = limit <= size - offset ? limit : size - offset;
                FS_SeekFile(&file, offset, 0);
                File_Read(&file, buffer, n);
                DC_StoreRange(buffer, n);
                Compression_UnpackLzChunk(&unpacker, buffer, n);
            }
            FS_CloseFile(&file);
            Task_InvokeLocked(buffer);
        }
        DC_FlushRange(dst, UNPACKED_SIZE(header));
        return dst;
    } else {
        int size = file.end - file.start;
        void *buffer = Task_PostLocked(size, alignment, group);
        File_Read(&file, buffer, size);
        FS_CloseFile(&file);
        DC_FlushRange(buffer, size);
        return buffer;
    }
}

void Task_Invoke(void *block) {
    Task_InvokeLocked(block);
}

/* Whether the heap has room for the unpacked file. */
int File_FitsMemory(const char *path, int alignment) {
    File file;
    char name[0x100];
    unsigned int header;
    const char *opened;
    int compressed;
    unsigned int available;

    opened = File_OpenForLanguage(&file, path, name);
    if (opened == 0) {
        return 0;
    }
    compressed = String_Find(opened, gLzPathMarker) != -1;
    available = Heap_GetLargestAlignedSpace(gMemoryState.heap, alignment);
    if (compressed) {
        File_Read(&file, &header, sizeof(header));
        DC_StoreRange(&header, sizeof(header));
        available = available >= UNPACKED_SIZE(header);
    } else {
        available = (unsigned)(file.end - file.start) <= available;
    }
    FS_CloseFile(&file);
    return available;
}

/* Loads the file to dst, unpacked, and returns its size. */
int File_LoadTo(const char *path, void *dst, int unused) {
    File file;
    char name[0x100];
    Unpacker unpacker;
    int header;
    const char *opened;
    int compressed;

    opened = File_OpenForLanguage(&file, path, name);
    if (opened == 0) {
        return 0;
    }
    compressed = String_Find(opened, gLzPathMarker) != -1;
    if (compressed) {
        int size = file.end - file.start;
        int offset = sizeof(header);
        int available;

        File_Read(&file, &header, offset);
        DC_StoreRange(&header, offset);
        available = Heap_GetLargestAlignedSpace(gMemoryState.heap, offset);
        if (available >= size) {
            void *buffer = Task_PostLocked(size, offset, 0);
            FS_SeekFile(&file, 0, 0);
            File_Read(&file, buffer, size);
            FS_CloseFile(&file);
            MI_UncompressLZ8(buffer, dst);
            Task_InvokeLocked(buffer);
        } else {
            void *buffer;
            int n;
            /* Unpack in chunks when the whole file will not fit. */
            int limit = (unsigned)available > (unsigned)size - 4 ? size - 4 : available;

            buffer = Task_PostLocked(limit, 4, 0);
            Compression_InitLzUnpacker(&unpacker, dst, &header);
            for (; offset < size; offset += n) {
                n = limit <= size - offset ? limit : size - offset;
                FS_SeekFile(&file, offset, 0);
                File_Read(&file, buffer, n);
                DC_StoreRange(buffer, n);
                Compression_UnpackLzChunk(&unpacker, buffer, n);
            }
            FS_CloseFile(&file);
            Task_InvokeLocked(buffer);
        }
        DC_StoreRange(dst, UNPACKED_SIZE(header));
        return UNPACKED_SIZE(header);
    } else {
        int size = file.end - file.start;
        File_Read(&file, dst, size);
        FS_CloseFile(&file);
        DC_StoreRange(dst, size);
        return size;
    }
}

int String_GetLength(const char *s) {
    int n = 0;

    while (*s++ != 0) {
        n++;
    }
    return n;
}

/* Position of the pattern in the text, or -1. */
int String_Find(const char *text, const char *pattern) {
    int length = String_GetLength(pattern);
    int size = String_GetLength(text);
    int i;

    for (i = 0; i < size - length + 1; i++) {
        if (pattern[0] == text[i]) {
            int j;
            int different = 0;
            for (j = 0; j < length; j++) {
                if (text[i + j] != pattern[j]) {
                    different = 1;
                    break;
                }
            }
            if (different == 0) {
                return i;
            }
        }
    }
    return -1;
}

/* Asks for a change of overlays: two indices of the overlay table (second may be -1) and the
 * function that runs after it, or null. */
void Overlay_Request(int first, int second, int (*start)(void)) {
    gMemoryState.requested = first;
    gMemoryState.requestedSecond = second;
    gMemoryState.pending = 1;
    gMemoryState.start = start;
}

/* Does the change, if one was asked for. */
void Overlay_RunRequest(void) {
    MemoryState *memory = &gMemoryState;
    if (!gMemoryState.pending) {
        return;
    }
    Memory_FreeGroups();
    Overlay_LoadRequested();
    if (memory->start != 0) {
        Scene_SetFunction(memory->start);
    }
    memory->pending = 0;
    memory->start = 0;
}

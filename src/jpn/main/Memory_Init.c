/* Loader of overlays and files. Its state is defined here, because the original loads the address
 * twice in three functions. mwccarm 2.0 does that only in the file that defines the variable. */
#include <nitro/fs.h>
#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/os_irq.h>
#include <runtime/string.h>

#include "../game/scene.h"

MemoryState data_02104e3c = {0};
typedef struct {
    int id, disableDma;
} OverlayInfo;
typedef struct {
    int disableDma, pad4;
} OverlayDma;
typedef struct {
    char pad00[0x24];
    int start;
    int end;
    int position;
    char pad30[0x18];
} File;
typedef struct {
    int unk00;
    int unk04;
    unsigned short unk08;
    u8 unk0a;
    u8 unk0b;
    u8 unk0c;
    u8 unk0d;
    u8 unk0e;
} Unpacker;
typedef struct {
    char *marker;
    char pad04[4];
    char *fallback;
} LanguagePaths;
extern LanguagePaths data_020c3d88;
extern char *data_020c3d8c[8];
extern OverlayInfo data_020c3da4[];
extern OverlayDma data_020c3da8[];
extern char data_020c3e64[];                  /* ".LZ" */
extern void *NNS_FndCreateExpHeapEx(void *address, unsigned int len, int options);
extern void *OS_AllocFromArenaLo(int idx, int size, int alignment);
extern int OS_GetArenaLo(int idx);
extern int OS_GetArenaHi(int idx);
extern int FS_TryLoadTable(void *buffer, int size);
extern int FS_UnloadOverlay(int target, int id);
extern int FS_SetDefaultDMA(int newval);
extern int File_Read(File *file, void *dst, int length);
extern int Overlay_LoadAndStart(int type);      /* load the overlay by ID */
extern unsigned func_0207d2c4(void *heap, int alignment);  /* largest available block */
/* Feed a chunk to the unpacker, and initialise it from a file header. */
extern int func_020947fc(Unpacker *p, void *src, int len);
extern void func_020948fc(Unpacker *p, void *dst, int *header);
extern void DC_StoreAll(void);
extern void func_020067dc(void);
int String_GetLength(const char *s);
int String_Find(const char *text, const char *pattern);

void Memory_Init(void) {
    MemoryState *memory = &data_02104e3c;
    int low, high, size, tableSize;

    Fill32(0, memory, sizeof(MemoryState));
    data_02104e3c.secondId = -1;
    data_02104e3c.loadedId = -1;
    low = OS_GetArenaLo(0);
    high = OS_GetArenaHi(0);
    size = (high & ~3) - ((low + 3) & ~3);
    data_02104e3c.heap = NNS_FndCreateExpHeapEx(OS_AllocFromArenaLo(0, size, 4), size, 0);
    OS_EnableIrqMask(0x40000);
    tableSize = FS_TryLoadTable(0, 0);
    FS_TryLoadTable(Task_PostLocked(tableSize, 4, 4), tableSize);
}

int Overlay_Load(int i) {
    if (data_020c3da8[i].disableDma == 1) {
        FS_SetDefaultDMA(-1);
    } else {
        FS_SetDefaultDMA(2);
    }
    return Overlay_LoadAndStart(data_020c3da4[i].id);
}

void Overlay_LoadRequested(void) {
    MemoryState *memory = &data_02104e3c;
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
    memory->loadedId = data_020c3da4[first].id;
    if (second != -1) {
        memory->secondId = data_020c3da4[second].id;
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

/* Opens the file in the player's language, or in the default one if there is none. Returns the
 * path of the opened file, or null. */
const char *File_OpenForLanguage(File *file, const char *path, char *name) {
    int marker = String_Find(path, data_020c3d88.marker);
    int result;

    if (marker != -1) {
        strcpy(name, path);
        path = name;
        name[marker] = *data_020c3d8c[gSave.language];
    }
    FS_InitFile(file);
    result = FS_OpenFile(file, path);
    if (result == 0 && marker != -1) {
        name[marker] = *data_020c3d88.fallback;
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

    compressed = String_Find(File_OpenForLanguage(&file, path, name), data_020c3e64) != -1;
    if (compressed) {
        int size = file.end - file.start;
        int offset = 4;
        int available;

        File_Read(&file, &header, offset);
        DC_StoreRange(&header, offset);
        dst = Task_PostLocked((unsigned)header >> 8, alignment, group);
        available = func_0207d2c4(data_02104e3c.heap, offset);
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
            /* Stream the compressed data when the whole file will not fit. */
            int limit = (unsigned)available > (unsigned)size - 4 ? size - 4 : available;

            buffer = Task_PostLocked(limit, alignment, group);
            func_020948fc(&unpacker, dst, &header);
            for (; offset < size; offset += n) {
                n = limit <= size - offset ? limit : size - offset;
                FS_SeekFile(&file, offset, 0);
                File_Read(&file, buffer, n);
                DC_StoreRange(buffer, n);
                func_020947fc(&unpacker, buffer, n);
            }
            FS_CloseFile(&file);
            Task_InvokeLocked(buffer);
        }
        DC_FlushRange(dst, (unsigned)header >> 8);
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
    compressed = String_Find(opened, data_020c3e64) != -1;
    available = func_0207d2c4(data_02104e3c.heap, alignment);
    if (compressed) {
        File_Read(&file, &header, 4);
        DC_StoreRange(&header, 4);
        available = available >= (header >> 8);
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
    compressed = String_Find(opened, data_020c3e64) != -1;
    if (compressed) {
        int size = file.end - file.start;
        int offset = 4;
        int available;

        File_Read(&file, &header, offset);
        DC_StoreRange(&header, offset);
        available = func_0207d2c4(data_02104e3c.heap, offset);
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
            /* Stream the compressed data when the whole file will not fit. */
            int limit = (unsigned)available > (unsigned)size - 4 ? size - 4 : available;

            buffer = Task_PostLocked(limit, 4, 0);
            func_020948fc(&unpacker, dst, &header);
            for (; offset < size; offset += n) {
                n = limit <= size - offset ? limit : size - offset;
                FS_SeekFile(&file, offset, 0);
                File_Read(&file, buffer, n);
                DC_StoreRange(buffer, n);
                func_020947fc(&unpacker, buffer, n);
            }
            FS_CloseFile(&file);
            Task_InvokeLocked(buffer);
        }
        DC_StoreRange(dst, (unsigned)header >> 8);
        return (unsigned)header >> 8;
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

/* Asks for a change of overlays. */
void Overlay_Request(int first, int second, int (*start)(void)) {
    data_02104e3c.requested = first;
    data_02104e3c.requestedSecond = second;
    data_02104e3c.pending = 1;
    data_02104e3c.start = start;
}

/* Does the change, if one was asked for. */
void Overlay_RunRequest(void) {
    MemoryState *memory = &data_02104e3c;
    if (!data_02104e3c.pending) {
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

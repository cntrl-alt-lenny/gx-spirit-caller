/* Loader of overlays and files. Its state is defined here, because the original loads the address
 * twice in three functions. mwccarm 2.0 does that only in the file that defines the variable. */
#include <nitro/fs.h>
#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/os_irq.h>
#include <runtime/string.h>

typedef struct { int cur0, cur1, ovl0, ovl1; unsigned loaded : 1; unsigned pending : 1; unsigned rest : 30; void *start; int f18; int heap; } Work;
Work data_02104f1c = {0};
typedef struct { int id; int w; } Pair;
typedef struct { int w, pad; } Kind;
typedef struct {
    char _pad0[0x24];
    int lo;
    int hi;
    int cur;
    char _pad30[0x18];
} File;
typedef struct {
    int f0;
    int f4;
    unsigned short f8;
    unsigned char fa;
    unsigned char fb;
    unsigned char fc;
    unsigned char fd;
    unsigned char fe;
} Unpacker;
typedef struct {
    void *field_0;
    char _pad_4[4];
    signed char *field_8;
} S_020c3e68_t;
typedef struct {
    int field_0;
    unsigned int idx : 3;
} S_02104f4c_t;

extern S_020c3e68_t data_020c3e68;
extern signed char *data_020c3e6c[8];
extern Pair data_020c3e84[];
extern Kind data_020c3e88[];
extern signed char data_020c3f44[];
extern S_02104f4c_t gSave;
extern void *Task_PostLocked(int size, int align, int flags);
extern void Task_InvokeLocked(void *p);
extern int  NNS_FndCreateExpHeapEx(void *start, int size, int flags);
extern void *OS_AllocFromArenaLo(int a0, int a1, int a2);
extern int  OS_GetArenaLo(int a0);
extern int  OS_GetArenaHi(int a0);
extern int  FS_TryLoadTable(void *a0, int a1);
extern int FS_UnloadOverlay(int target, int id);
extern int FS_SetDefaultDMA(int x);
extern int File_Read(File *file, void *buf, int len);
extern int func_02038b94(int id);
extern unsigned func_0207d3ac(int heap, int alignment);
extern int func_020948f0(Unpacker *p, void *src, int len);
extern void func_020949f0(Unpacker *p, void *dst, int *header);
extern void DC_StoreAll(void);
extern void Scene_SetFunction(void *start);
extern void func_020067f8(void);
extern void Memory_FreeGroups(void);
int String_GetLength(signed char *s);
int String_Find(signed char *text, signed char *pattern);

void Memory_Init(void)
{
    Work *w = &data_02104f1c;
    int top, cur, size, handle;
    Fill32(0, w, sizeof(Work));
    data_02104f1c.ovl1 = -1;
    data_02104f1c.ovl0 = -1;
    top = OS_GetArenaLo(0);
    cur = OS_GetArenaHi(0);
    size = (cur & ~3) - ((top + 3) & ~3);
    data_02104f1c.heap = NNS_FndCreateExpHeapEx(OS_AllocFromArenaLo(0, size, 4), size, 0);
    OS_EnableIrqMask(0x40000);
    handle = FS_TryLoadTable(0, 0);
    FS_TryLoadTable(Task_PostLocked(handle, 4, 4), handle);
}

int Overlay_Load(int i)
{
    if (data_020c3e88[i].w == 1) {
        FS_SetDefaultDMA(-1);
    } else {
        FS_SetDefaultDMA(2);
    }
    return func_02038b94(data_020c3e84[i].id);
}

void Overlay_LoadRequested(void)
{
    Work *w = &data_02104f1c;
    int c = w->ovl0;
    int d = w->ovl1;
    int a = w->cur0;
    int b = w->cur1;
    int loaded = w->loaded;
    int bad;
    if (loaded) {
        FS_UnloadOverlay(0, c);
        if (d != -1) FS_UnloadOverlay(0, d);
        w->loaded = 0;
    }
    bad = Overlay_Load(a) == 0;
    if (b != -1) bad |= Overlay_Load(b) == 0;
    DC_StoreAll();
    if (bad) return;
    w->loaded = 1;
    w->ovl0 = data_020c3e84[a].id;
    if (b != -1) w->ovl1 = data_020c3e84[b].id;
    else w->ovl1 = -1;
    func_020067f8();
}

/* Whether the file exists. */
int File_Exists(void *path) {
    File file;
    int r;
    FS_InitFile(&file);
    r = FS_OpenFile(&file, path);
    if (r != 0) {
        FS_CloseFile(&file);
    }
    return r;
}

/* Opens the file in the player's language, or in the default one if there is none. Returns the
 * path of the opened file, or null. */
signed char *File_OpenForLanguage(File *file, signed char *path, signed char *name) {
    int idx = String_Find(path, data_020c3e68.field_0);
    int result;
    if (idx != -1) {
        strcpy(name, path);
        path = name;
        name[idx] = *data_020c3e6c[gSave.idx];
    }
    FS_InitFile(file);
    result = FS_OpenFile(file, path);
    if (result == 0 && idx != -1) {
        name[idx] = *data_020c3e68.field_8;
        result = FS_OpenFile(file, path);
    }
    if (result == 0) {
        path = 0;
    }
    return path;
}

/* Loads the file into a new block, unpacked. */
void *File_Load(void *path, int align, int flags) {
    File file;
    signed char name[0x100];
    Unpacker ctx;
    int header;
    void *dst;
    int compressed;

    compressed = String_Find(File_OpenForLanguage(&file, path, name), data_020c3f44) != -1;
    if (compressed) {
        int size = file.hi - file.lo;
        int offset = 4;
        int available;

        File_Read(&file, &header, offset);
        DC_StoreRange(&header, offset);
        dst = Task_PostLocked((unsigned)header >> 8, align, flags);
        available = func_0207d3ac(data_02104f1c.heap, offset);
        if (available >= size) {
            void *buf = Task_PostLocked(size, align, flags);
            FS_SeekFile(&file, 0, 0);
            File_Read(&file, buf, size);
            FS_CloseFile(&file);
            MI_UncompressLZ8(buf, dst);
            Task_InvokeLocked(buf);
        } else {
            void *buf;
            int n;
            int limit = (unsigned)available > (unsigned)size - 4 ? size - 4 : available;

            buf = Task_PostLocked(limit, align, flags);
            func_020949f0(&ctx, dst, &header);
            for (; offset < size; offset += n) {
                n = limit <= size - offset ? limit : size - offset;
                FS_SeekFile(&file, offset, 0);
                File_Read(&file, buf, n);
                DC_StoreRange(buf, n);
                func_020948f0(&ctx, buf, n);
            }
            FS_CloseFile(&file);
            Task_InvokeLocked(buf);
        }
        DC_FlushRange(dst, (unsigned)header >> 8);
        return dst;
    } else {
        int size = file.hi - file.lo;
        void *buf = Task_PostLocked(size, align, flags);
        File_Read(&file, buf, size);
        FS_CloseFile(&file);
        DC_FlushRange(buf, size);
        return buf;
    }
}

void Task_Invoke(void *p) {
    Task_InvokeLocked(p);
}

/* Whether the heap has room for the unpacked file. */
int File_FitsMemory(void *path, int align) {
    File file;
    signed char name[0x100];
    unsigned int header;
    signed char *opened;
    int compressed;
    unsigned int available;

    opened = File_OpenForLanguage(&file, path, name);
    if (opened == 0) {
        return 0;
    }
    compressed = String_Find(opened, data_020c3f44) != -1;
    available = func_0207d3ac(data_02104f1c.heap, align);
    if (compressed) {
        File_Read(&file, &header, 4);
        DC_StoreRange(&header, 4);
        available = available >= (header >> 8);
    } else {
        available = (unsigned)(file.hi - file.lo) <= available;
    }
    FS_CloseFile(&file);
    return available;
}

/* Loads the file to dst, unpacked, and returns its size. */
int File_LoadTo(void *path, void *dst, int unused2) {
    File file;
    signed char name[0x100];
    Unpacker ctx;
    int header;
    signed char *opened;
    int compressed;

    opened = File_OpenForLanguage(&file, path, name);
    if (opened == 0) {
        return 0;
    }
    compressed = String_Find(opened, data_020c3f44) != -1;
    if (compressed) {
        int size = file.hi - file.lo;
        int offset = 4;
        int available;

        File_Read(&file, &header, offset);
        DC_StoreRange(&header, offset);
        available = func_0207d3ac(data_02104f1c.heap, offset);
        if (available >= size) {
            void *buf = Task_PostLocked(size, offset, 0);
            FS_SeekFile(&file, 0, 0);
            File_Read(&file, buf, size);
            FS_CloseFile(&file);
            MI_UncompressLZ8(buf, dst);
            Task_InvokeLocked(buf);
        } else {
            void *buf;
            int n;
            int limit = (unsigned)available > (unsigned)size - 4 ? size - 4 : available;

            buf = Task_PostLocked(limit, 4, 0);
            func_020949f0(&ctx, dst, &header);
            for (; offset < size; offset += n) {
                n = limit <= size - offset ? limit : size - offset;
                FS_SeekFile(&file, offset, 0);
                File_Read(&file, buf, n);
                DC_StoreRange(buf, n);
                func_020948f0(&ctx, buf, n);
            }
            FS_CloseFile(&file);
            Task_InvokeLocked(buf);
        }
        DC_StoreRange(dst, (unsigned)header >> 8);
        return (unsigned)header >> 8;
    } else {
        int size = file.hi - file.lo;
        File_Read(&file, dst, size);
        FS_CloseFile(&file);
        DC_StoreRange(dst, size);
        return size;
    }
}

int String_GetLength(signed char *s) {
    int n = 0;
    while (*s++ != 0) {
        n++;
    }
    return n;
}

/* Position of the pattern in the text, or -1. */
int String_Find(signed char *text, signed char *pattern)
{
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
            if (different == 0)
                return i;
        }
    }
    return -1;
}

/* Asks for a change of overlays. */
void Overlay_Request(int a, int b, void *start) {
    data_02104f1c.cur0 = a;
    data_02104f1c.cur1 = b;
    data_02104f1c.pending = 1;
    data_02104f1c.start = start;
}

/* Does the change, if one was asked for. */
void Overlay_RunRequest(void)
{
    Work *w = &data_02104f1c;
    if (!data_02104f1c.pending) return;
    Memory_FreeGroups();
    Overlay_LoadRequested();
    if (w->start != 0) Scene_SetFunction(w->start);
    w->pending = 0;
    w->start = 0;
}

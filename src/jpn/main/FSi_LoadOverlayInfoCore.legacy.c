#include <nitro/fs.h>

typedef struct {
    int a;
    int b;
} Pair;

typedef struct {
    int field_0;
    int field_4, field_8, field_c, field_10;
    char pad_14[4];
    int field_18;
    int field_1c;
} Obj_t;

typedef struct {
    char pad0[8];
    int ctx;
    unsigned int flags;
    char pad1[0x20];
    Pair rec;
} Self;

extern int FS_OpenFileDirect(int *file, int archive, int start, int end, int a4);
extern int FS_OpenFileFast(Self *self, Pair p);
extern Pair FS_GetOverlayFileID(const int *info);

int FSi_LoadOverlayInfoCore(int *out, int mode, unsigned int index, int ctx, int base0,
    unsigned int size0, int base1, unsigned int size1) {
    int io[18];
    unsigned int offset;
    int base;
    unsigned int size;

    if (mode == 0) {
        size = size0;
        base = base0;
    } else {
        size = size1;
        base = base1;
    }
    offset = index << 5;
    if (offset >= size) {
        return 0;
    }
    FS_InitFile((Obj_t *)io);
    if (FS_OpenFileDirect(io, ctx, base + offset, base + size, -1) == 0) {
        return 0;
    }
    if (FS_ReadFile(io, out, 0x20) != 0x20) {
        FS_CloseFile(io);
        return 0;
    }
    FS_CloseFile(io);
    out[8] = mode;
    if (FS_OpenFileFast((Self *)io, FS_GetOverlayFileID(out)) == 0) {
        return 0;
    }
    out[9] = io[9];
    out[10] = io[10] - io[9];
    FS_CloseFile(io);
    return 1;
}

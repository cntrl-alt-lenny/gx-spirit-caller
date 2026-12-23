#include <nitro/fs_inner.h>

typedef struct {
    int a;
    int b;
} Pair;

typedef struct {
    char pad0[8];
    int ctx;
    unsigned int flags;
    char pad1[0x30 - 0x10];
    Pair rec;
} Self;

int FS_OpenFileFast(Self *self, Pair p) {
    if (p.a == 0) {
        return 0;
    }
    self->ctx = p.a;
    self->rec = p;
    if (FSi_SendCommand(self, 6) == 0) {
        return 0;
    }
    self->flags |= 0x10;
    self->flags &= ~0x20;
    return 1;
}

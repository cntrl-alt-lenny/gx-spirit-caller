#include <nitro/fs_inner.h>

typedef struct {
    void *f_0;
    unsigned short f_4;
    unsigned short f_6;
    int f_8;
} Rec;

typedef struct {
    char pad0[8];
    void *ctx;
    unsigned int flags;
    char pad1[0x30 - 0x10];
    Rec rec;
} Self;

int func_02097d68(Self *self, Rec *src) {
    self->ctx = src->f_0;
    self->rec = *src;
    if (FSi_SendCommand(self, 2) == 0) {
        return 0;
    }
    self->flags |= 0x20;
    return 1;
}

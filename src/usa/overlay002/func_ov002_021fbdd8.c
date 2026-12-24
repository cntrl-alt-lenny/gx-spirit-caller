#include "ov002_core.h"

struct Ov002Fbec8Self {
    char _pad0[2];
    unsigned short f2_b0 : 1;
    unsigned short : 15;
    unsigned short f_4;
};

extern int Ov002_FindInGrave(unsigned bit, unsigned field9);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int bit, void *ptr, int zero);

int func_ov002_021fbdd8(struct Ov002Fbec8Self *self) {
    int idx;
    char *ptr;

    idx = Ov002_FindInGrave(self->f2_b0, ((unsigned)(self->f_4 << 17)) >> 23);
    ptr = data_ov002_022cf08c + (self->f2_b0 & 1) * 0x868 + 0x18 + 0x400 + idx * 4;
    Ov002_QueueRemoveFromPlayByGraveCopy(self->f2_b0, ptr, 0);
    return 1;
}

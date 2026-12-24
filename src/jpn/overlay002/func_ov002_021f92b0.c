/* func_ov002_021f92b0: guard func_ov002_0220889c(self,arg1)==0 -> -1; kind =
 * func_ov002_021f4994(self,arg1); if kind==1, resolve an index via
 * Ov002_FindInGrave and forward it to Ov002_QueueRemoveFromPlayByGraveCopy (same template as
 * the already-shipped func_ov002_021fbdd8). Return kind. */
#include "ov002_core.h"

struct Ov002F93a0Self {
    char _pad0[2];
    unsigned short f2_b0 : 1;
    unsigned short : 15;
    unsigned short f_4;
};

extern int func_ov002_0220889c(struct Ov002F93a0Self *self);
extern int func_ov002_021f4994(struct Ov002F93a0Self *self, int arg1);
extern int Ov002_FindInGrave(unsigned bit, unsigned field9);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int bit, void *ptr, int zero);

int func_ov002_021f92b0(struct Ov002F93a0Self *self, int arg1) {
    int kind;
    if (func_ov002_0220889c(self) == 0)
        return -1;
    kind = func_ov002_021f4994(self, arg1);
    if (kind == 1) {
        int idx = Ov002_FindInGrave(self->f2_b0, ((unsigned)(self->f_4 << 17)) >> 23);
        char *ptr = data_ov002_022cf08c + (self->f2_b0 & 1) * 0x868 + 0x18 + 0x400 + idx * 4;
        Ov002_QueueRemoveFromPlayByGraveCopy(self->f2_b0, ptr, 0);
    }
    return kind;
}

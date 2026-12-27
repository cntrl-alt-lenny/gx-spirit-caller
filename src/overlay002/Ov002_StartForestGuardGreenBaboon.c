#include "ov002_core.h"

typedef unsigned short u16;

extern int Ov002_GetLifePointCost(struct Ov002Self *card);
extern int Ov002_StartOptionalActivation(struct Ov002Self *effect, int previous);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int amount);

int Ov002_StartForestGuardGreenBaboon(struct Ov002Self *self, int arg1) {
    u16 s2 = *(u16 *)((char *)self + 2);
    unsigned int xorval = self->b0 ^ (((unsigned int)(s2 << 17)) >> 31);

    int called = Ov002_GetLifePointCost(self);

    if (((int (*)(struct Ov002Self *, int))Ov002_CanActivateSpecialSummonWithFreeZone)(self, arg1) == 0)
        return -1;

    int off = (xorval & 1) * 0x868;
    int count = *(int *)((char *)data_ov002_022cf16c + off);
    if (count <= called)
        return -1;

    int r = Ov002_StartOptionalActivation(self, arg1);
    if (r == 1)
        Ov002_QueueLoseLifePointsAsCost(xorval, called);
    return r;
}

#include "ov002_core.h"

typedef int (*Fn2)(struct Ov002Self *, int);

extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern int func_ov002_021ca3f0(int a, int b);

int Ov002_CanActivateRemoveTwoForSummon(struct Ov002Self *self, int arg1) {
    if (Ov002_CanRemoveFromGrave(self->b0, self->b0) == 0) return 0;
    if (Ov002_CountListableCards(self->b0, self->f0, 0) < 2) return 0;
    if (((Fn2)Ov002_CanActivateSpecialSummonWithFreeZone)(self, arg1) == 0) return 0;
    return func_ov002_021ca3f0(self->b0, 0x15be) != 0;
}

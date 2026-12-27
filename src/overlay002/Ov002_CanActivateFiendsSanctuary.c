/* Check Ov002_CanActivateSpecialSummonWithFreeZone before testing 0x1639. */
#include "ov002_core.h"

extern int func_ov002_021ca3f0(int a, int b);

int Ov002_CanActivateFiendsSanctuary(struct Ov002Self *self, int arg1) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) == 0)
        return 0;
    return func_ov002_021ca3f0(self->b0, 0x1639) != 0;
}

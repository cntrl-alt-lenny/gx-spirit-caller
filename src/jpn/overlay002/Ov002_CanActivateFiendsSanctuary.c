/* Check Ov002_CanActivateSpecialSummonWithFreeZone before testing 0x1639. */
#include "ov002_core.h"
#include "../game/ov002_effect.h"

extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

int Ov002_CanActivateFiendsSanctuary(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) == 0)
        return 0;
    return Ov002_IsSummonTypeAndAttributeAllowed(self->player, 0x1639) != 0;
}

#include "../game/ov002_effect.h"

/* Ov002_CanActivateSuperConductorTyranno: Sibling of 0220d504 with inverted polarity. */

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateSuperConductorTyranno(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_SlotHasEffect(self->player, self->slot, self->id) != 0) return 0;
    return Ov002_CanActivateOncePerTurn(self, arg1);
}

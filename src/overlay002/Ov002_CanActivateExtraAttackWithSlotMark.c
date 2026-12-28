#include "game/ov002_effect.h"

/* Ov002_CanActivateExtraAttackWithSlotMark: C-39b helper(bit0, multi5, f0) == 0 → return 0; tail. */

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CanActivateExtraAttack(Ov002Effect *effect, Ov002Effect *context);

int Ov002_CanActivateExtraAttackWithSlotMark(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_SlotHasEffect(self->player, self->slot, self->id) == 0) return 0;
    return Ov002_CanActivateExtraAttack(self, arg1);
}

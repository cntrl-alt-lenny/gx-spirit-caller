#include "game/ov002_effect.h"
#include "game/ov002_areas.h"

/* Ov002_CanActivateSummonWithPlayerMark: C-39b helper1(bit0, 11, f0) eq-check + tail-call. */

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateSummonWithPlayerMark(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_SlotHasEffect(self->player, PLAYER_EFFECTS, self->id) == 0) return 0;
    return Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1);
}

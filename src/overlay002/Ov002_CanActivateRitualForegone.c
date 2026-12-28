#include "game/ov002_effect.h"
#include "game/ov002_areas.h"

/* Ov002_CanActivateRitualForegone: C-39b helper1(bit0, 11, f0) ne-check + tail-call.
 *
 * Same helper1 signature as Ov002_CanActivateInstantFusion and 02206954, different polarity:
 * here `!= 0 → return 0`.
 */

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, Ov002Effect *context);

int Ov002_CanActivateRitualForegone(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_SlotHasEffect(self->player, PLAYER_EFFECTS, self->id) != 0) return 0;
    return Ov002_CanActivateSummonFromHandList(self, arg1);
}

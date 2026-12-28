#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"

/* Same helper1 signature as Ov002_CanActivateInstantFusion and 02206864, different polarity:
 * here `!= 0 → return 0`.
 */

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, Ov002Effect *context);

int Ov002_CanActivateRitualForegone(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_SlotHasEffect(self->player, PLAYER_EFFECTS, self->id) != 0) return 0;
    return Ov002_CanActivateSummonFromHandList(self, arg1);
}

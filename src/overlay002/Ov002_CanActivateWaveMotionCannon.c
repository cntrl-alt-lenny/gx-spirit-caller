#include "game/ov002_effect.h"
#include "game/ov002_leave_field.h"

/* The card itself must be able to go to the Graveyard. */
int Ov002_CanActivateWaveMotionCannon(Ov002Effect *effect) {
    return Ov002_CanSlotGoToGrave(effect->player, effect->slot) != 0;
}

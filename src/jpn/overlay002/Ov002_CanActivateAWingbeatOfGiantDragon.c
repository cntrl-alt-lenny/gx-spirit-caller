#include "../game/ov002_effect_steps.h"

/* The slot test asks for a Spell or Trap to destroy while targets[1] is 1, and for a face-up Dragon
 * of level 5 or higher of the player's own while it is 0. Both must exist. */
int Ov002_CanActivateAWingbeatOfGiantDragon(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    effect->targets[1] = 1;
    if (Ov002_CountFittingSlots(effect) == 0) {
        return 0;
    }
    effect->targets[1] = 0;
    return Ov002_CountFittingSlots(effect) != 0 ? 2 : 0;
}

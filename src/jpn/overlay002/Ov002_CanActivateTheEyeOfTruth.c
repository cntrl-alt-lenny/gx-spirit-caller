#include "../game/ov002_effect.h"

/* Ov002_CanActivateTheEyeOfTruth: helper(1-bit0); bool tail.
 *
 * Variant V2, size 0x28.
 */

extern int Ov002_FindSpellInHand(int player);

int Ov002_CanActivateTheEyeOfTruth(Ov002Effect *self) {
    return Ov002_FindSpellInHand(1 - self->player) >= 0;
}

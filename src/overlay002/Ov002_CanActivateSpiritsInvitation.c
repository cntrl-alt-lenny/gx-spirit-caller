#include "game/ov002_effect.h"

/* Ov002_CanActivateSpiritsInvitation: helper(1-bit0); bool tail.
 *
 * Variant V2, size 0x28. Bool-from-helper
 * recipe + arg variant.
 */

extern int Ov002_CountMonsters(int player);

int Ov002_CanActivateSpiritsInvitation(Ov002Effect *self) {
    return Ov002_CountMonsters(1 - self->player) != 0;
}

#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"

/* Ov002_CanActivateAxeOfDespair: helper(bit0, -1); bool tail.
 *
 * Variant V1, size 0x28. Bool-from-helper
 * recipe + arg variant.
 */

int Ov002_CanActivateAxeOfDespair(Ov002Effect *self) {
    return Ov002_CountTributableMonstersExcept(self->player, ~0) != 0;
}

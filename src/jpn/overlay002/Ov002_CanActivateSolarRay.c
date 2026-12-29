#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"

/* Ov002_CanActivateSolarRay: helper(bit0, 1); bool tail.
 *
 * Variant V3, size 0x28. Bool-from-helper
 * recipe + arg variant.
 */

int Ov002_CanActivateSolarRay(Ov002Effect *self) {
    return Ov002_CountFaceUpMonstersOfAttribute(self->player, 1) > 0;
}

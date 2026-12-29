#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"

/* Ov002_CanActivateShiensSpy: helper(self, 1-bit0); bool tail.
 *
 * Variant V4, size 0x28. Bool-from-helper
 * recipe + arg variant.
 */

int Ov002_CanActivateShiensSpy(Ov002Effect *self) {
    return Ov002_CountFreeMonsterZonesFor(self, 1 - self->player) != 0;
}

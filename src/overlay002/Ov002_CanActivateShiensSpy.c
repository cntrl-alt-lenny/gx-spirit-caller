#include "game/ov002_effect.h"

/* Ov002_CanActivateShiensSpy: helper(self, 1-bit0); bool tail.
 *
 * Variant V4, size 0x28. Bool-from-helper
 * recipe + arg variant.
 */

extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);

int Ov002_CanActivateShiensSpy(Ov002Effect *self) {
    return Ov002_CountFreeMonsterZonesFor(self, 1 - self->player) != 0;
}

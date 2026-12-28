#include "../game/display_tables.h"

/* gG3dMatColorOwnMasks -- 8-entry bitmask-merge table (32 bytes).
 *
 * Sole consumer G3d_ApplyMaterial indexes it twice with independent
 * runtime-variable indices, each explicitly masked `and rX,rX,#0x7`
 * before an `lsl #0x2` word load -- the mod-8 mask directly proves 8
 * valid entries (not just size-inferred). Each word is used as a
 * `(default & ~mask) | (override & mask)` bitfield-merge constant.
 */

const unsigned int gG3dMatColorOwnMasks[8] = {
    0x00000000, 0x00007fff, 0x7fff0000, 0x7fff7fff,
    0x00008000, 0x0000ffff, 0x7fff8000, 0x7fffffff,
};

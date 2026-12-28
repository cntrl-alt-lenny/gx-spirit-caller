#include "../game/ov002_effect.h"

/* Ov002_CanActivateWaveMotionCannon: single-bl helper(bit0, fld5) != 0 (interleaved
 * 2-bitfield).
 *
 *     push {r3, lr}; ldrh r0; lsl r1, r0, #26; lsl r2, r0, #31; lsr r0; lsr r1
 *     bl helper(bit0, fld5); cmp #0; movne #1; moveq #0; pop
 */

extern int Ov002_CanSlotGoToGrave(int player, int index);

int Ov002_CanActivateWaveMotionCannon(Ov002Effect *self) {
    return Ov002_CanSlotGoToGrave(self->player, self->slot) != 0;
}

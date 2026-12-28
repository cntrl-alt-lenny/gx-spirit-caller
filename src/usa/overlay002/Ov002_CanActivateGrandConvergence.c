#include "../game/ov002_effect.h"

/* Ov002_CanActivateGrandConvergence: helper(bit0, 0x1a1a) > 0.
 *
 *   ldrh r0; ldr r1, [pc, #N] (= 0x1a1a); lsl/lsr → bit0
 *   bl helper(bit0, 0x1a1a); cmp #0; movgt #1; movle #0; pop
 */

extern int Ov002_CountFaceUpSlotMatches(int self, int code);

int Ov002_CanActivateGrandConvergence(Ov002Effect *self) {
    return Ov002_CountFaceUpSlotMatches(self->player, 0x1a1a) > 0;
}

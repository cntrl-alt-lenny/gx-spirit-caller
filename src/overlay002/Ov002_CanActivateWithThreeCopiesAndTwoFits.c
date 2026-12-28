#include "game/ov002_effect.h"

/* Ov002_CanActivateWithThreeCopiesAndTwoFits: C-39b tag-check (==3) + sign-check bool tail.
 *
 * Orig (56 B):
 *   stmdb sp!, {r4, lr}
 *   mov   r4, r0
 *   ldrh  r0, [r4, #0x2]
 *   ldrh  r1, [r4, #0x0]              ; r1 = self->id
 *   mov   r0, r0, lsl #0x1f
 *   mov   r0, r0, lsr #0x1f            ; r0 = bit0
 *   bl    Ov002_CountFaceUpCardsOf          ; helper1(bit0, f0)
 *   cmp   r0, #0x3
 *   movne r0, #0x0
 *   ldmneia sp!, {r4, pc}              ; early-return 0 if != 3
 *   mov   r0, r4
 *   bl    Ov002_CountFittingSlots          ; helper2(self)
 *   cmp   r0, #0x2
 *   movge r0, #0x1
 *   movlt r0, #0x0
 *   pop   {r4, pc}
 */

extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountFittingSlots(Ov002Effect *effect);

int Ov002_CanActivateWithThreeCopiesAndTwoFits(Ov002Effect *self) {
    if (Ov002_CountFaceUpCardsOf(self->player, self->id) != 3) return 0;
    return Ov002_CountFittingSlots(self) >= 2;
}

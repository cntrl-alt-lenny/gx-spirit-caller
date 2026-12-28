#include "game/ov002_effect.h"

/* Ov002_CanActivateExhaustingSpell: C-39b cross-call compare with add — return
 * helper(bit0) + helper(1-bit0) > 0.
 *
 * Orig (60 B, 15 ARM insns):
 *   stmdb sp!, {r4, lr}
 *   mov  r4, r0
 *   ldrh r0, [r4, #0x2]
 *   mov  r0, r0, lsl #0x1f
 *   mov  r0, r0, lsr #0x1f             ; r0 = bit0
 *   bl   Ov002_CountSpellCountersOf
 *   ldrh r1, [r4, #0x2]
 *   mov  r4, r0                        ; r4 = helper(bit0)
 *   mov  r0, r1, lsl #0x1f
 *   mov  r0, r0, lsr #0x1f
 *   rsb  r0, r0, #0x1                  ; r0 = 1 - bit0
 *   bl   Ov002_CountSpellCountersOf
 *   add  r0, r4, r0                    ; sum
 *   cmp  r0, #0x0
 *   movgt r0, #0x1
 *   movle r0, #0x0
 *   pop  {r4, pc}
 */

extern int Ov002_CountSpellCountersOf(int v);

int Ov002_CanActivateExhaustingSpell(Ov002Effect *self) {
    int n = Ov002_CountSpellCountersOf(self->player);
    return n + Ov002_CountSpellCountersOf(1 - self->player) > 0;
}

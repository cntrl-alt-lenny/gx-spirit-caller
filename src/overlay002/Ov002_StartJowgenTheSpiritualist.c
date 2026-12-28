#include "game/ov002_effect.h"

/* Ov002_StartJowgenTheSpiritualist: three-arg helper (bit0,0,1), return 1.
 *
 * Orig (0x24, 9 ARM insns):
 *
 *     push  {r3, lr}
 *     ldrh  r0, [r0, #2]
 *     mov   r1, #0                    ; const #0 BEFORE bitfield extract
 *     mov   r2, #1                    ; const #1 BEFORE bitfield extract
 *     lsl   r0, r0, #31
 *     lsr   r0, r0, #31              ; r0 = bit0
 *     bl    Ov002_RequestRandomDiscard       ; helper(bit0, 0, 1)
 *     mov   r0, #1
 *     pop   {r3, pc}
 *
 * Bitfield recipe + 3-arg helper with two literal args.
 */

extern void Ov002_RequestRandomDiscard(int player, int opposingEffect, int count);

int Ov002_StartJowgenTheSpiritualist(Ov002Effect *self) {
    Ov002_RequestRandomDiscard(self->player, 0, 1);
    return 1;
}

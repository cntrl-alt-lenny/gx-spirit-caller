#include "game/ov002_areas.h"

/* Ov002_ReturnSlotToHand: C-42 — bit-set + 4-arg helper + tst-bool tail.
 *
 *   push {r4, lr}
 *   add r1, r2, r1, lsl #4         ; bit = c + (b << 4)
 *   mov r2, #1; mov r4, r2, lsl r1  ; mask = 1 << bit
 *   mov r1, r4; mov r2, #0xb; mov r3, #0
 *   bl Ov002_MoveSlotsByEffect(a, mask, 0xb, 0)
 *   tst r4, r0; movne r0, #1; moveq r0, #0
 *   pop
 */

extern int Ov002_MoveSlotsByEffect(int a, unsigned int mask, int kind, int flags);

int Ov002_ReturnSlotToHand(int a, int b, int c) {
    int bit = c + (b << 4);
    unsigned int mask = 1u << bit;
    return (Ov002_MoveSlotsByEffect(a, mask, HAND, 0) & mask) ? 1 : 0;
}

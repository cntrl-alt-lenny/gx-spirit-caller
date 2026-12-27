#include "game/ov002_areas.h"

/* Ov002_RemoveSlotFromPlay: C-42 — bit-set + 3-arg helper + tst-bool tail.
 *
 *   push {r4, lr}
 *   add r1, r2, r1, lsl #4
 *   mov r2, #1; mov r4, r2, lsl r1
 *   mov r1, r4; mov r2, #0xf
 *   bl Ov002_MoveSlotsByEffect(a, mask, 0xf)        ; no r3 set — 3-arg call
 *   tst r4, r0; movne r0, #1; moveq r0, #0
 *   pop
 */

extern int Ov002_MoveSlotsByEffect(int a, unsigned int mask, int kind, int flags);

int Ov002_RemoveSlotFromPlay(int a, int b, int c, int arg3) {
    int bit = c + (b << 4);
    unsigned int mask = 1u << bit;
    return (Ov002_MoveSlotsByEffect(a, mask, REMOVED, arg3) & mask) ? 1 : 0;
}

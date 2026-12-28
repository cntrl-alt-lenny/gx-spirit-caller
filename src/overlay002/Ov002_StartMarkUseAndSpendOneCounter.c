#include "game/ov002_effect.h"

/* Ov002_StartMarkUseAndSpendOneCounter: C-39b 2-helper sequence (no compare).
 *
 * Orig (48 B, 12 ARM insns):
 *   stmdb sp!, {r4, lr}
 *   mov   r4, r0
 *   bl    Ov002_StartMarkOncePerTurn       ; helper1(self)
 *   ldrh  r0, [r4, #0x2]
 *   mov   r3, r0, lsl #0x1f         ; preserve halfword in r0 for 2nd extract
 *   mov   r1, r0, lsl #0x1a         ; second bitfield extract from halfword
 *   mov   r0, r3, lsr #0x1f         ; r0 = bit0
 *   mov   r1, r1, lsr #0x1b         ; r1 = 5-bit field at bit position 1
 *   bl    Ov002_QueueChangeUncappedCounters       ; helper2(bit0, multi5)
 *   mov   r0, #0x1
 *   pop   {r4, pc}
 *
 * Brief 228 Shape α-like (2-helper sequence) but no helper-return reuse —
 * helper1's return is discarded; helper2 gets (bit0, multi5) extracted
 * from self->f2.
 */

extern int Ov002_StartMarkOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern void Ov002_QueueChangeUncappedCounters(int bit, int multi, int sentinel);

int Ov002_StartMarkUseAndSpendOneCounter(Ov002Effect *self, Ov002Effect *arg1) {
    Ov002_StartMarkOncePerTurn(self, arg1);
    Ov002_QueueChangeUncappedCounters(self->player, self->slot, ~0);
    return 1;
}

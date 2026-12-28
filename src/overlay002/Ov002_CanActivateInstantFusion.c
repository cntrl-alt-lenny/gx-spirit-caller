#include "game/ov002_areas.h"

/* Ov002_CanActivateInstantFusion: C-39b helper-check + tail-call.
 *
 * Orig (56 B):
 *   stmdb sp!, {r3, r4, r5, lr}
 *   mov   r5, r0
 *   ldrh  r0, [r5, #0x2]
 *   mov   r4, r1                   ; r4 = arg1
 *   ldrh  r2, [r5, #0x0]
 *   mov   r0, r0, lsl #0x1f
 *   mov   r0, r0, lsr #0x1f         ; r0 = bit0
 *   mov   r1, #0xb                  ; r1 = 11
 *   bl    Ov002_SlotHasEffect       ; helper1(bit0, 11, f0)
 *   cmp   r0, #0x0
 *   movne r0, #0x0
 *   ldmneia sp!, {r3, r4, r5, pc}   ; early-return 0 if != 0
 *   mov   r0, r5
 *   mov   r1, r4
 *   bl    Ov002_CanActivateSpecialSummonFromList       ; tail-call helper2(self, arg1)
 *   pop   {r3, r4, r5, pc}
 */

struct F0220dc9c_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F0220dc9c_Self {
    unsigned short f0;
    struct F0220dc9c_F2 f2;
};

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonFromList(struct F0220dc9c_Self *effect, struct Ov002Effect *arg1);

int Ov002_CanActivateInstantFusion(struct F0220dc9c_Self *self, struct Ov002Effect *arg1) {
    if (Ov002_SlotHasEffect(self->f2.bit0, PLAYER_EFFECTS, self->f0) != 0) return 0;
    return Ov002_CanActivateSpecialSummonFromList(self, arg1);
}

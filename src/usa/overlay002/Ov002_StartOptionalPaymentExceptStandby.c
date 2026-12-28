#include "../game/ov002_effect.h"

/* Ov002_StartOptionalPaymentExceptStandby: tag6 bitfield + helper-tail.
 *
 *     push {r3, lr}
 *     ldrh r2, [r0, #2]; lsl/lsr → tag6
 *     cmp r2, #2; moveq r0, #1; popeq
 *     bl Ov002_StartOptionalLifePointCost
 *     pop
 *
 * Gotcha 7: 2-arg pass-through forces bitfield temp to r2.
 */

extern int Ov002_StartOptionalLifePointCost(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_StartOptionalPaymentExceptStandby(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event == 2) return 1;
    return Ov002_StartOptionalLifePointCost(self, arg);
}

/* Ov002_ResolveOfferingsToTheDoomed: helper1(self); helper2(bit0, 0, 1); return 0.
 *
 *   push {r4, lr}; mov r4, r0
 *   bl helper1(self)                  ; r0 still = self at this point
 *   ldrh r0, [r4, #2]; mov r1, #0; mov r2, #1; lsl/lsr → bit0
 *   bl helper2(bit0, 0, 1)
 *   mov r0, #0; pop
 */

#include "../game/ov002_effect.h"

extern int Ov002_TryDestroyFirstTarget(Ov002Effect *effect);
extern void Ov002_QueueSetPlayerFlag(int player, int bit, int enabled);

int Ov002_ResolveOfferingsToTheDoomed(Ov002Effect *effect) {
    Ov002_TryDestroyFirstTarget(effect);
    Ov002_QueueSetPlayerFlag(effect->player, 0, 1);
    return 0;
}

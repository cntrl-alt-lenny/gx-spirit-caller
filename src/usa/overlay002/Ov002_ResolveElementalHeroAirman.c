#include "../game/ov002_effect.h"

/* Ov002_ResolveElementalHeroAirman: family e77f605c sibling of Ov002_ResolveDragonsGunfire — same
 * dispatch shape, case helpers Ov002_ResolveDestroyCountedTargets / Ov002_ResolveAddDeckChoiceToHand.
 *
 *     push  {r3, lr}
 *     ldrh  r2, [r0, #0xc]
 *     cmp   r2, #0x1
 *     beq   .L_case1
 *     cmp   r2, #0x2
 *     beq   .L_case2
 *     b     .L_default
 *  .L_case1:
 *     bl    Ov002_ResolveDestroyCountedTargets
 *     pop   {r3, pc}
 *  .L_case2:
 *     bl    Ov002_ResolveAddDeckChoiceToHand
 *     pop   {r3, pc}
 *  .L_default:
 *     mov   r0, #0x0
 *     pop   {r3, pc}
 *
 * gotcha 7: pass-through `arg` (r1) keeps r1 live, pushing the tag temp
 * to r2 (orig) rather than r1.
 */

extern int Ov002_ResolveDestroyCountedTargets(Ov002Effect *effect);
extern int Ov002_ResolveAddDeckChoiceToHand(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveElementalHeroAirman(Ov002Effect *self, Ov002Effect *arg) {
    switch (self->targets[2]) {
    case 1:
        return Ov002_ResolveDestroyCountedTargets(self);
    case 2:
        return Ov002_ResolveAddDeckChoiceToHand(self, arg);
    }
    return 0;
}

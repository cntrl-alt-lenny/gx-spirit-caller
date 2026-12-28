#include "../game/ov002_effect.h"

/* Ov002_ResolveDragonsGunfire: family e77f605c — dispatch on a u16 tag field at
 * offset 0xc; two cases tail to a helper, default returns 0.
 *
 *     push  {r3, lr}
 *     ldrh  r2, [r0, #0xc]
 *     cmp   r2, #0x1
 *     beq   .L_case1
 *     cmp   r2, #0x2
 *     beq   .L_case2
 *     b     .L_default
 *  .L_case1:
 *     bl    Ov002_ResolveLifePointChanges
 *     pop   {r3, pc}
 *  .L_case2:
 *     bl    Ov002_ResolveDestroyTarget
 *     pop   {r3, pc}
 *  .L_default:
 *     mov   r0, #0x0
 *     pop   {r3, pc}
 *
 * gotcha 7: the pass-through `arg` (r1) keeps r1 live across the calls,
 * pushing the tag temp to r2 (orig) rather than r1.
 */

extern int Ov002_ResolveLifePointChanges(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_ResolveDestroyTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveDragonsGunfire(Ov002Effect *self, Ov002Effect *arg) {
    switch (self->targets[2]) {
    case 1:
        return Ov002_ResolveLifePointChanges(self, arg);
    case 2:
        return Ov002_ResolveDestroyTarget(self, arg);
    }
    return 0;
}

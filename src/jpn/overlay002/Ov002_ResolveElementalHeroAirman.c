/* Ov002_ResolveElementalHeroAirman: family e77f605c sibling of Ov002_ResolveDragonsGunfire — same
 * dispatch shape, case helpers func_ov002_022320f0 / Ov002_ResolveAddDeckChoiceToHand.
 *
 *     push  {r3, lr}
 *     ldrh  r2, [r0, #0xc]
 *     cmp   r2, #0x1
 *     beq   .L_case1
 *     cmp   r2, #0x2
 *     beq   .L_case2
 *     b     .L_default
 *  .L_case1:
 *     bl    func_ov002_022320f0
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

struct S022221a8 {
    char pad[0xc];
    unsigned short tag;
};

extern int func_ov002_022320f0(void *effect);
extern int Ov002_ResolveAddDeckChoiceToHand(void *effect, int arg);

int Ov002_ResolveElementalHeroAirman(struct S022221a8 *self, int arg) {
    switch (self->tag) {
    case 1:
        return func_ov002_022320f0(self);
    case 2:
        return Ov002_ResolveAddDeckChoiceToHand(self, arg);
    }
    return 0;
}

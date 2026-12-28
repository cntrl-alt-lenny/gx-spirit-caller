/* G2d_ApplyCellFrame: guarded follow-up call. If NNS_G2dSetAnimCtrlCurrentFrame(p)
 * returns 0, return (predicated `ldmeqia`). Else
 * call ApplyCurrentAnimResult_(p).
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    NNS_G2dSetAnimCtrlCurrentFrame
 *     cmp   r0, #0x0
 *     ldmeqia sp!, {r4, pc}
 *     mov   r0, r4
 *     bl    ApplyCurrentAnimResult_
 *     ldmia sp!, {r4, pc}
 */

extern int NNS_G2dSetAnimCtrlCurrentFrame(void *controller, int frame);
struct CellAnimation;
extern void ApplyCurrentAnimResult_(struct CellAnimation *anim);

void G2d_ApplyCellFrame(void *p, int arg1) {
    int r = NNS_G2dSetAnimCtrlCurrentFrame(p, arg1);
    if (r == 0) return;
    ApplyCurrentAnimResult_(p);
}

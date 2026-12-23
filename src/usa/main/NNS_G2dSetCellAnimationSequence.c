/* NNS_G2dSetCellAnimationSequence: 2-call helper, both with same arg.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    NNS_G2dBindAnimCtrl
 *     mov   r0, r4
 *     bl    ApplyCurrentAnimResult_
 *     ldmia sp!, {r4, pc}
 */

extern int NNS_G2dBindAnimCtrl(int x);
extern int ApplyCurrentAnimResult_(int x);

int NNS_G2dSetCellAnimationSequence(int x) {
    NNS_G2dBindAnimCtrl(x);
    return ApplyCurrentAnimResult_(x);
}

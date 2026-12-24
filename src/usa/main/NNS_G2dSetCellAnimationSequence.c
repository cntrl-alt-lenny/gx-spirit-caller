/* NNS_G2dSetCellAnimationSequence: 2-call helper, both with same arg.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    NNS_G2dBindAnimCtrl
 *     mov   r0, r4
 *     bl    ApplyCurrentAnimResult_
 *     ldmia sp!, {r4, pc}
 */

extern int NNS_G2dBindAnimCtrl(int x, int);
extern void ApplyCurrentAnimResult_(int x);

void NNS_G2dSetCellAnimationSequence(int x, int arg1) {
    NNS_G2dBindAnimCtrl(x, arg1);
    ApplyCurrentAnimResult_(x);
}

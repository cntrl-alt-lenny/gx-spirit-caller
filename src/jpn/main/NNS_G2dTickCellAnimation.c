/* NNS_G2dTickCellAnimation: twin of func_0207fc20 with different first
 * callee.
 */

extern int NNS_G2dTickAnimCtrl(void *p, int);
extern void ApplyCurrentAnimResult_(void *p);

void NNS_G2dTickCellAnimation(void *p, int arg1) {
    int r = NNS_G2dTickAnimCtrl(p, arg1);
    if (r == 0) return;
    ApplyCurrentAnimResult_(p);
}

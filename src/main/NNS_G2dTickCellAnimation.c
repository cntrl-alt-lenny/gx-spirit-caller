/* NNS_G2dTickCellAnimation: twin of func_0207fd08 with different first
 * callee.
 */

extern int NNS_G2dTickAnimCtrl(void *p, int);
extern int ApplyCurrentAnimResult_(void *p);

int NNS_G2dTickCellAnimation(void *p, int arg1) {
    int r = NNS_G2dTickAnimCtrl(p, arg1);
    if (r == 0) return r;
    return ApplyCurrentAnimResult_(p);
}

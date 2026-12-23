/* NNS_G2dTickCellAnimation: twin of func_0207fd08 with different first
 * callee.
 */

extern int NNS_G2dTickAnimCtrl(void *p);
extern int ApplyCurrentAnimResult_(void *p);

int NNS_G2dTickCellAnimation(void *p, int unused1) {
    int r = NNS_G2dTickAnimCtrl(p);
    if (r == 0) return r;
    return ApplyCurrentAnimResult_(p);
}

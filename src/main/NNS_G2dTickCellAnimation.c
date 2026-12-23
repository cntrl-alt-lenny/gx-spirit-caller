/* NNS_G2dTickCellAnimation: twin of func_0207fd08 with different first
 * callee.
 */

extern int func_0207e92c(void *p);
extern int func_0207fda4(void *p);

int NNS_G2dTickCellAnimation(void *p, int unused1) {
    int r = func_0207e92c(p);
    if (r == 0) return r;
    return func_0207fda4(p);
}

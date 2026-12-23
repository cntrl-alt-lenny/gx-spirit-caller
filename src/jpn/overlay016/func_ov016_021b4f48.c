/* func_ov016_021b4f48: sibling of 021b3398 on the +44 object slot (builder layer
 * 1, no live-handle guard) — bind, optional palette, build, show+flip. */
#include "ov016_core.h"
extern void func_0201e7ac(int obj, int pal);
extern void func_0201e910(int a, int b, void *coords, int d, int e, int f, int g, int h, int i, int j, int k, int l);
extern void func_0201e798(int obj, int a);
extern void NNS_G2dTickCellAnimation(int obj, int a);
void func_ov016_021b4f48(void *arg0, int arg1, int arg2, unsigned short *arg3) {
    char *p = arg0;
    int coords[2];
    int obj = *(int *)(p + arg1 * 4 + 44);
    coords[0] = arg3[0] << 12;
    coords[1] = arg3[1] << 12;
    if (arg2 != -1) func_0201e7ac(obj, (unsigned short)arg2);
    func_0201e910(1, *(int *)(obj + 44), coords, 0, 0, 0, arg3[4], arg3[3], 0, 0, 0, 0);
    if (arg2 != -1) return;
    func_0201e798(obj, 1);
    NNS_G2dTickCellAnimation(obj, 4096);
}

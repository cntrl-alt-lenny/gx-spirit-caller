/* func_ov002_02218764: clone of Ov002_ResolveReverseTrap.
 */

extern void Ov002_AddPlayerEffect(int a, int b, int c, int d);

int func_ov002_02218764(unsigned short *p) {
    Ov002_AddPlayerEffect(0, *p, 1, 0);
    return 0;
}

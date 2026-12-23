/* func_02021428: guard on p->f4; if zero return 0, else clear bit0
 * of p->f0, set *(int*)data_02194260 = 1, return 1. */
extern char data_02194260[];

int func_02021428(int *p) {
    int *q = (int *)data_02194260;
    if (p[1] == 0) return 0;
    p[0] &= ~1;
    *q = 1;
    return 1;
}

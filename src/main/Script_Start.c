/* Script_Start: guard on p->f4; if zero return 0, else clear bit0
 * of p->f0, set *(int*)data_02194340 = 1, return 1. */
extern char data_02194340[];

int Script_Start(int *p) {
    int *q = (int *)data_02194340;
    if (p[1] == 0) return 0;
    p[0] &= ~1;
    *q = 1;
    return 1;
}

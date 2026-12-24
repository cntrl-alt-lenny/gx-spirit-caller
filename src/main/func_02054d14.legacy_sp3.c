extern int SOC_RecvFrom(int a, int b, int c, int d, void *e);
extern int func_02054ea8(int a0, int a1);

int func_02054d14(int a, int b, int c, int d, unsigned char *e, int *f) {
    *e = (unsigned char)*f;
    int r = SOC_RecvFrom(a, b, c, d, e);
    int v = *e;
    *f = v;
    return func_02054ea8(r, -1);
}

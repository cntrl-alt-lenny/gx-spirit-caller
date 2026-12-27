extern int SOC_RecvFrom(int sock, int buf, int size, int flags, void *from);
extern int Gs_CheckSocketResult(int result, int fallback);

int func_02054d14(int a, int b, int c, int d, unsigned char *e, int *f) {
    *e = (unsigned char)*f;
    int r = SOC_RecvFrom(a, b, c, d, e);
    int v = *e;
    *f = v;
    return Gs_CheckSocketResult(r, -1);
}

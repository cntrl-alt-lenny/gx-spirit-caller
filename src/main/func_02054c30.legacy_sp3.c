extern int SOC_GetSockName(int, void *);
extern int Gs_CheckSocketResult(int a0, int a1);

int func_02054c30(int a, unsigned char *b, int *c) {
    int r;
    *b = (unsigned char)*c;
    r = SOC_GetSockName(a, b);
    *c = *b;
    return Gs_CheckSocketResult(r, -1);
}

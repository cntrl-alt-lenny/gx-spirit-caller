extern int SOC_GetSockName(int self, void *out);
extern int Gs_CheckSocketResult(int result, int fallback);

int func_02054bbc(int a, unsigned char *b, int *c) {
    int r;
    *b = (unsigned char)*c;
    r = SOC_GetSockName(a, b);
    *c = *b;
    return Gs_CheckSocketResult(r, -1);
}

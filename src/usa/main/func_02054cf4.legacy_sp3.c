extern int SOC_Accept(int socket, void *dst);
extern int Gs_CheckSocketResult(int result, int fallback);

int func_02054cf4(int a, unsigned char *b, int *c) {
    int r;
    *b = (unsigned char)*c;
    r = SOC_Accept(a, b);
    *c = *b;
    return Gs_CheckSocketResult(r, -1);
}

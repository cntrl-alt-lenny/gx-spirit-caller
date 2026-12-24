extern int SOC_Accept(int, void *);
extern int Gs_CheckSocketResult(int a0, int a1);

int func_02054d68(int a, unsigned char *b, int *c) {
    int r;
    *b = (unsigned char)*c;
    r = SOC_Accept(a, b);
    *c = *b;
    return Gs_CheckSocketResult(r, -1);
}

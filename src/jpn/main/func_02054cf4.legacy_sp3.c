extern int SOC_Accept(int a);
extern int func_02054e34(int a0, int a1);

int func_02054cf4(int a, unsigned char *b, int *c) {
    int r;
    *b = (unsigned char)*c;
    r = SOC_Accept(a);
    *c = *b;
    return func_02054e34(r, -1);
}

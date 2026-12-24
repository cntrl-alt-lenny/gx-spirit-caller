extern int SOC_GetSockName(int a);
extern int func_02054e34(int a0, int a1);

int func_02054bbc(int a, unsigned char *b, int *c) {
    int r;
    *b = (unsigned char)*c;
    r = SOC_GetSockName(a);
    *c = *b;
    return func_02054e34(r, -1);
}

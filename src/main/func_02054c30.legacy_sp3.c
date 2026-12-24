extern int SOC_GetSockName(int a);
extern int func_02054ea8(int a0, int a1);

int func_02054c30(int a, unsigned char *b, int *c) {
    int r;
    *b = (unsigned char)*c;
    r = SOC_GetSockName(a);
    *c = *b;
    return func_02054ea8(r, -1);
}

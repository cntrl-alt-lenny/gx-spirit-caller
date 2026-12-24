extern int SOC_Accept(int a);
extern int func_02054ea8(int a0, int a1);

int func_02054d68(int a, unsigned char *b, int *c) {
    int r;
    *b = (unsigned char)*c;
    r = SOC_Accept(a);
    *c = *b;
    return func_02054ea8(r, -1);
}

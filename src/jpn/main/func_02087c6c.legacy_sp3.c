extern void func_02095014(unsigned char tracks, int, int value);

void func_02087c6c(unsigned char **pp, int arg1, int arg2) {
    unsigned char *p = *pp;
    if (p == 0) return;
    func_02095014(p[60], arg1, arg2);
}

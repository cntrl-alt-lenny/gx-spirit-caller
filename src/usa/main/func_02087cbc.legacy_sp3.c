/* If the handle is in use, pass byte 60 and both arguments to the helper. */
extern void func_02095158(unsigned char x, unsigned int, int);

void func_02087cbc(unsigned char **pp, unsigned int arg1, int arg2) {
    unsigned char *p = *pp;
    if (p == 0) return;
    func_02095158(p[60], arg1, arg2);
}

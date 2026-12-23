extern int func_020aecd8(unsigned short *dst, unsigned int size, const unsigned short *format, void *args);

int func_020aecb0(unsigned short *a0, unsigned int a1, const unsigned short *a2, ...) {
    unsigned int addr = ((unsigned int)&a2 & ~3) + sizeof(a2);
    void *args = (void *)addr;
    return func_020aecd8(a0, a1, a2, args);
}

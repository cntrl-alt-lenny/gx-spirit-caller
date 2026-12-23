extern int func_020aedcc(unsigned short *dst, unsigned int size, const unsigned short *format, void *args);

int func_020aeda4(unsigned short *a0, unsigned int a1, const unsigned short *a2, ...) {
    unsigned int addr = ((unsigned int)&a2 & ~3) + sizeof(a2);
    void *args = (void *)addr;
    return func_020aedcc(a0, a1, a2, args);
}

extern int vswprintf(unsigned short *data, unsigned int size, const unsigned short *format,
    void *args);

int swprintf(unsigned short *a0, unsigned int a1, const unsigned short *a2, ...) {
    unsigned int addr = ((unsigned int)&a2 & ~3) + sizeof(a2);
    void *args = (void *)addr;

    return vswprintf(a0, a1, a2, args);
}

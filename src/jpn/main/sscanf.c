extern int vsscanf(int a0, int a1, void *args);

int sscanf(int a0, int a1, ...) {
    unsigned int addr = ((unsigned int)&a1 & ~3) + sizeof(a1);
    void *args = (void *)addr;
    return vsscanf(a0, a1, args);
}

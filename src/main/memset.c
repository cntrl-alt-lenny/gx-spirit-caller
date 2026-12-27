extern void func_020a7480(unsigned char *dst, int value, unsigned int size);

void *memset(void *dst, int value, int size) {
    func_020a7480(dst, value, size);
    return dst;
}

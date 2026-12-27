extern void func_020a738c(unsigned char *dst, int value, unsigned int size);

void *memset(void *dst, int value, int size) {
    func_020a738c(dst, value, size);
    return dst;
}

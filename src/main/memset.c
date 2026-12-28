extern void Runtime_FillBytes(unsigned char *dst, int value, unsigned int size);

void *memset(void *dst, int value, int size) {
    Runtime_FillBytes(dst, value, size);
    return dst;
}

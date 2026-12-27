extern int mbtowc(int dst, int src, int length);
extern int func_020aace8(const char *s);

unsigned int mbstowcs(unsigned short *dst, const char *src, unsigned int size) {
    unsigned int used;
    int remaining = func_020aace8(src);

    used = 0;
    int count;

    if (dst != 0) {
        for (; used < size; used++) {
            if (*src != 0) {
                count = mbtowc((int)dst++, (int)src, remaining);
                if (count > 0) {
                    src += count;
                    remaining -= count;
                } else {
                    return -1;
                }
            } else {
                *dst = 0;
                break;
            }
        }
    }
    return used;
}

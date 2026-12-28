extern int mbtowc(unsigned short *dst, const char *src, unsigned int length);
extern int Runtime_GetStringLength(const char *s);

unsigned int mbstowcs(unsigned short *dst, const char *src, unsigned int size) {
    unsigned int used;
    int remaining = Runtime_GetStringLength(src);

    used = 0;
    int count;

    if (dst != 0) {
        for (; used < size; used++) {
            if (*src != 0) {
                count = mbtowc(dst++, src, remaining);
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

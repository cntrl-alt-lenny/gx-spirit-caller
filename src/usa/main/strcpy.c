char *strcpy(char *dst, const char *src) {
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    unsigned int align = (unsigned int)s & 3;
    unsigned int word;
    unsigned int bits;

    if (((unsigned int)d & 3) == align) {
        if (align != 0) {
            if ((*d = *s) == 0) {
                return dst;
            }
            align = 3 - align;
            while (align != 0) {
                if ((*++d = *++s) == 0) {
                    return dst;
                }
                -- align;
            }
            ++ d;
            ++s;
        }
        word = *(const unsigned int *)s;
        if (((word + 0xfefefeff) & ~word & 0x80808080) == 0) {
            d -= 4;
            do {
                d += 4;
                *(unsigned int *)d = word;
                s += 4;
                word = *(const unsigned int *)s;
                bits = word + 0xfefefeff;
                bits &= ~word;
            } while ((bits & 0x80808080) == 0);
            d += 4;
        }
    }
    if ((*d = *s) == 0) {
        return dst;
    }
    do {
        ++s;
        ++d;
    } while ((*d = *s) != 0);
    return dst;
}

/* z = x - y on decimal digit strings (C runtime number formatting). */
typedef struct {
    char sign;
    char unk1;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[32];
        unsigned char unk21;
    } sig;
} decimal;

void func_020b0cbc(decimal *z, const decimal *x, const decimal *y) {
    int zlen, dexp;
    const unsigned char *jbegin;
    unsigned char *ibegin, *i;
    const unsigned char *jend, *jn;
    unsigned char *iend;
    unsigned char dl;
    unsigned char *first;

    *z = *x;
    if (y->sig.text[0] == 0)
        return;

    zlen = z->sig.length;
    if (zlen < y->sig.length)
        zlen = y->sig.length;
    dexp = z->exp - y->exp;
    zlen += dexp;
    if (zlen > 32)
        zlen = 32;
    while (z->sig.length < zlen)
        z->sig.text[z->sig.length++] = 0;

    ibegin = z->sig.text;
    i = ibegin + zlen;
    if (y->sig.length + dexp < zlen)
        i = ibegin + (y->sig.length + dexp);
    jbegin = y->sig.text;
    jend = jbegin + (i - ibegin - dexp);
    jn = jend;

    while (i > ibegin && jend > jbegin) {
        --i;
        --jend;
        if (*i < *jend) {
            unsigned char *k = i - 1;
            while (*k == 0)
                --k;
            while (k != i) {
                --*k;
                *++k += 10;
            }
        }
        *i -= *jend;
    }

    if (jn - jbegin < y->sig.length) {
        int round_down = 0;
        int n = jn - jbegin;
        if (*jn < 5) {
            round_down = 1;
        } else if (*jn == 5) {
            const unsigned char *je = y->sig.text + y->sig.length;
            for (++jn; jn < je; ++jn) {
                if (*jn != 0)
                    goto done;
            }
            i = ibegin + n + dexp - 1;
            if (*i & 1)
                round_down = 1;
        }
        if (round_down) {
            if (*i < 1) {
                unsigned char *k = i - 1;
                while (*k == 0)
                    --k;
                while (k != i) {
                    --*k;
                    *++k += 10;
                }
            }
            *i -= 1;
        }
    }

done:
    for (first = ibegin; *first == 0; ++first)
        ;
    if (first > ibegin) {
        dl = (unsigned char)(first - ibegin);
        z->exp -= dl;
        iend = ibegin + z->sig.length;
        for (; first < iend; ++first, ++ibegin)
            *ibegin = *first;
        z->sig.length -= dl;
    }

    {
        unsigned char *begin = z->sig.text;
        unsigned char *last = begin + z->sig.length;
        while (last > begin) {
            if (*--last != 0)
                break;
        }
        z->sig.length = (unsigned char)(last - begin + 1);
    }
}

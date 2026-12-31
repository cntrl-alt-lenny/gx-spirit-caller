#include "../game/dwc_session.h"

int Dwc_DecodeBase64Variant(const char *src, unsigned int len, char *dst, unsigned int size)
{
    char buf[4];
    int bits;
    char *out;
    unsigned i;
    char *p;
    int n;
    int need;
    char c;
    int j;

    if (len & 3) {
        return -1;
    }
    bits = 0;
    for (i = 0; i < len; i++) {
        if (src[i] != '*') {
            bits += 6;
        }
    }
    if (dst == 0) {
        return bits / 8;
    }
    need = bits / 8;
    if (size < need) {
        return -1;
    }
    if (len == 0) {
        *dst = 0;
        return 0;
    }
    out = dst;
    do {
        for (j = 0, p = buf; j < 4; j++, p++) {
            c = src[j];
            if (c >= 'A' && c <= 'Z') {
                *p = c - 'A';
            } else if (c >= 'a' && c <= 'z') {
                *p = c - 'G';
            } else if (c >= '0' && c <= '9') {
                *p = c + 4;
            } else if (c == '.') {
                *p = 62;
            } else if (c == '-') {
                *p = 63;
            } else {
                *p = 0;
            }
        }
        src += 4;
        out[0] = (buf[0] << 2) | (buf[1] >> 4);
        n = out + 1 - dst;
        if (n >= need) {
            break;
        }
        out[1] = (buf[1] << 4) | (buf[2] >> 2);
        n = out + 2 - dst;
        if (n >= need) {
            break;
        }
        out[2] = (buf[2] << 6) | buf[3];
        out += 3;
        n = out - dst;
    } while (n < need);
    return n;
}

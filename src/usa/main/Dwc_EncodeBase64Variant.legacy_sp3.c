#include "../game/data_strings.h"

#include <nitro/mi.h>

extern void MI_CpuCopyBytes(const void *, void *, unsigned int);
int Dwc_EncodeBase64Variant(const void *data, unsigned int len, char *dst, unsigned int capacity) {
    const unsigned char *src = data;
    unsigned int size = (len % 3 ? 4 : 0) + len / 3 * 4;
    int n;
    int count;
    const unsigned char *end;
    char *out;
    unsigned char buf[3];
    if (dst == 0) {
        return size;
    }
    if (capacity < size) {
        return -1;
    }
    end = src + len;
    out = dst;
    while (src != end) {
        n = end - src;
        int bits = n * 8;
        count = bits / 6 + (bits % 6 ? 1 : 0);
        if (n >= 3) {
            n = 3;
        }
        MI_CpuFill8(buf, 0, 3);
        MI_CpuCopyBytes(src, buf, n);
        out[0] = gDwcBase64VariantDigits[buf[0] >> 2];
        if (count < 2) {
            out[1] = 0x2a;
        } else {
            out[1] = gDwcBase64VariantDigits[((buf[0] << 4) & 0x3f) | (buf[1] >> 4)];
        }
        if (count < 3) {
            out[2] = 0x2a;
        } else {
            out[2] = gDwcBase64VariantDigits[((buf[1] << 2) & 0x3f) | (buf[2] >> 6)];
        }
        if (count < 4) {
            out[3] = 0x2a;
        } else {
            out[3] = gDwcBase64VariantDigits[buf[2] & 0x3f];
        }
        src += n;
        out += 4;
    }
    return out - dst;
}


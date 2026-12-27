#include <nitro/cps_hash.h>

extern void ssl_sha1_char_from_long(void *dst, void *src, int n);
extern unsigned char data_02101fd4[64];

void CPSi_sha1_result(void *context, void *output) {
    unsigned int field18;
    int shifted;
    int len;

    ssl_sha1_char_from_long(output, (char *)context + 0x14, 8);

    field18 = *(unsigned int *)((char *)context + 0x18);
    shifted = (field18 >> 3) & 0x3f;
    if (shifted < 0x38) {
        len = 0x38 - shifted;
    } else {
        len = 0x78 - shifted;
    }
    CPSi_sha1_calc(context, data_02101fd4, len);

    CPSi_sha1_calc(context, output, 8);
    ssl_sha1_char_from_long(output, context, 0x14);
}

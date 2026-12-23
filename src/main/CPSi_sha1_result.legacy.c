#include <nitro/cps_hash.h>

extern void ssl_sha1_char_from_long(void *dst, void *src, int n);
extern unsigned char data_021020b4[64];

void CPSi_sha1_result(void *a0, void *a1) {
    unsigned int field18;
    int shifted;
    int len;

    ssl_sha1_char_from_long(a1, (char *)a0 + 0x14, 8);

    field18 = *(unsigned int *)((char *)a0 + 0x18);
    shifted = (field18 >> 3) & 0x3f;
    if (shifted < 0x38) {
        len = 0x38 - shifted;
    } else {
        len = 0x78 - shifted;
    }
    CPSi_sha1_calc(a0, data_021020b4, len);

    CPSi_sha1_calc(a0, a1, 8);
    ssl_sha1_char_from_long(a1, a0, 0x14);
}

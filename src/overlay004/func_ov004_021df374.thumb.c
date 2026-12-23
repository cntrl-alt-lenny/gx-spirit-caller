#pragma thumb on
#include "ov004_warp.h"
/* Writes an address as "00:09:BF:...". Returns the length. */
int func_ov004_021df374(char *out, const WarpMac *mac) {
    const u8 *in = mac->bytes;
    char *p = out;
    int i;
    for (i = 0; i < 6; i++) {
        p += func_ov004_021df3b0(p, *in++);
        if (i < 5) *p++ = ':';
    }
    *p = 0;
    return p - out;
}

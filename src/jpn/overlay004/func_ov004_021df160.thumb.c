#pragma thumb on
#include "ov004_warp.h"
/* Writes an address as "00:09:BF:...". Returns the length. */
int func_ov004_021df160(char *out, const WarpMac *mac) {
    const u8 *in = mac->bytes;
    char *p = out;
    int i;
    for (i = 0; i < 6; i++) {
        p += func_ov004_021df19c(p, *in++);
        if (i < 5) *p++ = ':';
    }
    *p = 0;
    return p - out;
}

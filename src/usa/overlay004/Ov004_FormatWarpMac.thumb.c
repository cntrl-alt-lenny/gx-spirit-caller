#pragma thumb on
#include "ov004_warp.h"

/* Writes an address as "00:09:BF:...". Returns the length. */
int Ov004_FormatWarpMac(char *out, const WarpMac *mac) {
    const u8 *in = mac->bytes;
    char *p = out;
    int i;

    for (i = 0; i < 6; i++) {
        p += Ov004_FormatWarpByte(p, *in++);
        if (i < 5) {
            *p++ = ':';
        }
    }
    *p = 0;
    return p - out;
}

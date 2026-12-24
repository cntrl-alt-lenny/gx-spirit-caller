#pragma thumb on
#include "ov004_warp.h"

/* Writes a byte as two hex digits. Returns the length. */
int Ov004_FormatWarpByte(char *out, s8 value) {
    char *p = out;
    int i;
    int digit = ((u8)value & 0xf0) >> 4;

    for (i = 0; i < 2; i++) {
        if (digit <= 9) {
            *p++ = digit + '0';
        } else {
            *p++ = digit - 10 + 'A';
        }
        digit = (u8)value & 0xf;
    }
    *p = 0;
    return p - out;
}

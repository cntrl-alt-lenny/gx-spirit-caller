#pragma thumb on
#include "ov004_warp.h"

/* Turns hex digits into bytes. Returns 0 at anything else. */
int Ov004_ParseWarpHex(u8 *out, const char *text, int length) {
    int value = 0;
    int i;

    for (i = 0; i < length; i++) {
        switch (text[i]) {
        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            value += text[i] - '0';
            break;
        case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
            value += text[i] - 'a' + 10;
            break;
        case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
            value += text[i] - 'A' + 10;
            break;
        default:
            return 0;
        }
        if (i % 2 == 0) {
            value <<= 4;
        } else {
            out[i / 2] = value;
            value = 0;
        }
    }
    return 1;
}

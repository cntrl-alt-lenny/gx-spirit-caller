#pragma thumb on
#include "ov004_warp.h"

/* The exclusive or of two blocks of the key wrap. */
void Ov004_XorKeyWrapBlocks(const u8 *a, const u8 *b, u8 *out) {
    out[0] = a[0] ^ b[0];
    out[1] = a[1] ^ b[1];
    out[2] = a[2] ^ b[2];
    out[3] = a[3] ^ b[3];
    out[4] = a[4] ^ b[4];
    out[5] = a[5] ^ b[5];
    out[6] = a[6] ^ b[6];
    out[7] = a[7] ^ b[7];
}

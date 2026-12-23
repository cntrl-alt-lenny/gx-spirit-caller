#pragma thumb on
#include "ov004_warp.h"
/* Little-endian bytes to words, for MD5. */
void func_ov004_021df29c(u32 *out, const u8 *in, u32 size) {
    u32 i, j;
    for (i = 0, j = 0; j < size; i++, j += 4) {
        out[i] = (u32)in[j] | ((u32)in[j + 1] << 8) | ((u32)in[j + 2] << 16) | ((u32)in[j + 3] << 24);
    }
}

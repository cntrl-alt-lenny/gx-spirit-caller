#pragma thumb on
#include "ov004_warp.h"
/* memcpy, for MD5. */
void func_ov004_021df280(u8 *dst, const u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) dst[i] = src[i];
}

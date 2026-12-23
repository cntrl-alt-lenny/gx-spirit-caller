#pragma thumb on
#include "ov004_warp.h"
/* memset, for MD5. */
void func_ov004_021df268(u8 *dst, int value, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) ((char *)dst)[i] = (char)value;
}

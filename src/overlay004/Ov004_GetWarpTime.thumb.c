#pragma thumb on
#include "ov004_warp.h"

/* The time in milliseconds. */
u32 Ov004_GetWarpTime(void) {
    return OS_GetTick() * 64 / 33514;
}

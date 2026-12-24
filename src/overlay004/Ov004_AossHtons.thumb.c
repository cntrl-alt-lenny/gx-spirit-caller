#pragma thumb on
#include "ov004_aoss.h"

/* htons. */
u16 Ov004_AossHtons(u16 x) {
    u32 high = (x >> 8) & 0xff;
    u32 low = (x << 8) & 0xff00;

    return high | low;
}

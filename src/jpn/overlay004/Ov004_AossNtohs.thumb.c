#pragma thumb on
#include "ov004_aoss.h"

/* ntohs. */
u16 Ov004_AossNtohs(u16 x) {
    u32 high = (x >> 8) & 0xff;
    u32 low = (x << 8) & 0xff00;

    return high | low;
}

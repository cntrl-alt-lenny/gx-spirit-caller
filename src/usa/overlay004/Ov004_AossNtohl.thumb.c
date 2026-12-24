#pragma thumb on
#include "ov004_aoss.h"

/* ntohl. */
u32 Ov004_AossNtohl(u32 x) {
    return ((x << 24) & 0xff000000) | (((x << 8) & 0x00ff0000) |
                                       (((x >> 24) & 0xff) | ((x >> 8) & 0x0000ff00)));
}

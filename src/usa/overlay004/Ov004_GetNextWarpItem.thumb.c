#pragma thumb on
#include "ov004_warp.h"

/* The next item of a message; 0 at the end. */
u8 *Ov004_GetNextWarpItem(u8 **position, u8 *end, int *type, int *length) {
    u8 *p = *position;

    if (p >= end) {
        return 0;
    }
    *type = WARP_SWAP16(((WarpItem *)p)->type);
    *length = WARP_SWAP16(((WarpItem *)p)->length);
    p += 4;
    *position = p + (((*length + 4 + 7) & ~7) - 4);
    return p;
}

#pragma thumb on
#include "ov004_warp.h"

/* Adds an item to a message. Returns where the next one goes. */
u8 *Ov004_AddWarpItem(u8 *out, int type, const void *data, int size) {
    WarpItem *item = (WarpItem *)out;
    int padded;

    __builtin__clear(item, 4);
    item->type = WARP_SWAP16(type);
    padded = ((size + 4 + 7) & ~7) - 4;
    item->length = WARP_SWAP16(size);
    out = item->value;
    memset(out, 0, padded);
    memcpy(out, data, size);
    return out + padded;
}

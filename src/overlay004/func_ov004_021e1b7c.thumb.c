#pragma thumb on
#include "ov004_warp.h"
/* Adds an item to a message. Returns where the next one goes. */
u8 *func_ov004_021e1b7c(u8 *out, int type, const void *data, int size) {
    WarpItem *item = (WarpItem *)out;
    int padded;
    __builtin__clear(item, 4);
    item->type = WARP_SWAP16(type);
    padded = ((size + 4 + 7) & ~7) - 4;
    item->length = WARP_SWAP16(size);
    out = item->value;
    func_020a73d4(out, 0, padded);
    func_020a7368(out, data, size);
    return out + padded;
}

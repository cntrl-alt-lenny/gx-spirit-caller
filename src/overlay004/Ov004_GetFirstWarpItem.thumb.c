#pragma thumb on
#include "ov004_warp.h"

/* The first item of a message. */
u8 *Ov004_GetFirstWarpItem(WarpMessage *message, int *type, int *length) {
    u8 *position = message->items;

    return Ov004_GetNextWarpItem(&position, position + WARP_SWAP16(message->length), type, length);
}

#pragma thumb on
#include "ov004_warp.h"

/* Makes a message of one item. Returns its size. The length is left in our own
 * byte order; Ov004_MakeWarpPacket writes it again. */
int Ov004_MakeWarpMessage(WarpMessage *message, int type, const void *data, int size) {
    int total;

    __builtin__clear(message, 8);
    total = Ov004_AddWarpItem(message->items, type, data, size) - (u8 *)message;
    message->length = total - 8;
    return total;
}

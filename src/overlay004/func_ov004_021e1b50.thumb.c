#pragma thumb on
#include "ov004_warp.h"
/* Makes a message of one item. Returns its size. The length is left in our own
 * byte order; func_ov004_021e1be4 writes it again. */
int func_ov004_021e1b50(WarpMessage *message, int type, const void *data, int size) {
    int total;
    __builtin__clear(message, 8);
    total = func_ov004_021e1b7c(message->items, type, data, size) - (u8 *)message;
    message->length = total - 8;
    return total;
}

#pragma thumb on
#include "ov004_warp.h"
/* The first item of a message. */
u8 *func_ov004_021e1a94(WarpMessage *message, int *type, int *length) {
    u8 *position = message->items;
    return func_ov004_021e1acc(&position, position + WARP_SWAP16(message->length), type, length);
}

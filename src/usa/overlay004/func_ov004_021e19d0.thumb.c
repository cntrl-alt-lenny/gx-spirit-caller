#pragma thumb on
#include "ov004_warp.h"
/* Puts a message into a packet, wrapped if there is a key. Returns the size of the
 * packet. */
int func_ov004_021e19d0(WarpPacket *packet, int type, WarpMessage *message, int size, const u8 *key) {
    u8 *end = (u8 *)packet;
    int sum = 0;
    u8 *p;
    __builtin__clear(message, 8);
    message->length = WARP_SWAP16(size - 8);
    if (key != 0) {
        func_ov004_021e0b94(packet->message, (u8 *)message, size, key, 16);
        size += 8;
    } else {
        func_020a7274(packet->message, message, size);
    }
    __builtin__clear(packet, 6);
    packet->type = WARP_SWAP16(type);
    packet->length = WARP_SWAP16(size);
    end += 6;           /* the header */
    end += size;
    for (p = (u8 *)packet; p < end; p++) sum += *p;
    *(u16 *)end = WARP_SWAP16(sum);
    return end + 2 - (u8 *)packet;
}

#pragma thumb on
#include "ov004_warp.h"

/* The message of a packet; 0 if its sum is wrong. */
u8 *Ov004_OpenWarpPacket(WarpPacket *packet, int *type, int *length) {
    int sum = 0;
    u8 *end;
    u8 *p;

    *type = WARP_SWAP16(packet->type);
    *length = WARP_SWAP16(packet->length);
    end = packet->message + *length;
    for (p = (u8 *)packet; p < end; p++) {
        sum += *p;
    }
    if ((u16)sum != WARP_SWAP16(*(u16 *)end)) {
        return 0;
    }
    return packet->message;
}

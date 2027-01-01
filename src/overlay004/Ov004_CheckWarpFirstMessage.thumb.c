#pragma thumb on
#include "ov004_warp.h"

/* Checks the first message of the access point. */
int Ov004_CheckWarpFirstMessage(WarpPacket *packet, int *wantsMac) {
    int type;
    int size;
    int itemType;
    int itemSize;
    u8 *position = Ov004_OpenWarpPacket(packet, &type, &size);
    int first = 0;
    int second = 0;
    int mac = 0;
    u8 *end;
    u8 *value;

    if (position == 0) {
        return 0;
    }
    if (type != WARP_PACKET_FIRST) {
        return 0;
    }
    end = position + size;
    position += 8;
    while ((value = Ov004_GetNextWarpItem(&position, end, &itemType, &itemSize)) != 0) {
        switch (itemType) {
        case 1:
            first = WARP_SWAP16(*(u16 *)value);
            break;
        case 2:
            second = WARP_SWAP16(*(u16 *)value);
            break;
        case 5:
            mac = WARP_SWAP16(*(u16 *)value);
            break;
        }
    }
    if (first != 1 || second != 1) {
        return 0;
    }
    if (mac >= 1) {
        *wantsMac = 1;
    } else {
        *wantsMac = 0;
    }
    return 1;
}

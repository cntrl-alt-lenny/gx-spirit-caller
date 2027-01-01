#pragma thumb on
#include "ov004_warp.h"

/* Makes the answer to the first message. Returns its size. */
int Ov004_MakeWarpFirstAnswer(WarpPacket *packet) {
    u16 one = WARP_SWAP16(1);
    WarpKinds kinds = gOv004_WarpKinds;
    u8 *p;

    p = Ov004_AddWarpItem(gOv004_WarpMessageOut, 1, &one, sizeof(one));
    p = Ov004_AddWarpItem(p, 2, &one, sizeof(one));
    if (gOv004_WarpWantsMac != 0) {
        p = Ov004_AddWarpItem(p, 5, &one, sizeof(one));
    }
    p = Ov004_AddWarpItem(p, 3, &kinds, sizeof(kinds));
    if (gOv004_WarpWantsMac != 0) {
        p = Ov004_AddWarpItem(p, 4, &gOv004_WarpOwnMac, sizeof(gOv004_WarpOwnMac));
    }
    return Ov004_MakeWarpPacket(packet, WARP_PACKET_FIRST_ANSWER, &gOv004_WarpMessage,
                                p - (u8 *)gOv004_WarpMessageOut + 8, 0);
}

#pragma thumb on
#include "ov004_warp.h"

/* Sends a packet to everybody on the network. */
int Ov004_BroadcastWarpPacket(int socket, const void *data, int size) {
    WarpSockaddr to;
    u8 ownAddress[4];

    to.length = sizeof(to);
    to.family = 2;
    to.address = 0xffffffff;
    to.port = WARP_SWAP16(WARP_PORT);
    SOC_U32to4U8(SOCL_GetHostID(), ownAddress);
    return Ov004_SendWarpPacketTo(socket, &to, ownAddress, data, size);
}

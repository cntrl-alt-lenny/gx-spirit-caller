#pragma thumb on
#include "ov004_warp.h"

/* Sends a packet; the address is not used. */
int Ov004_SendWarpPacket(int socket, WarpSockaddr *unused, const void *data, int size) {
    return Ov004_BroadcastWarpPacket(socket, data, size);
}

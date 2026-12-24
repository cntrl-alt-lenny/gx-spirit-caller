#pragma thumb on
#include "ov004_warp.h"

/* Sends a packet. Returns -4 when that fails. */
int Ov004_SendWarpPacketTo(int socket, WarpSockaddr *to, u8 *ownAddress, const void *data,
                           int size) {
    int result = SOC_SendTo(socket, data, size, 0, to);

    if (result < 0) {
        result = -4;
    }
    return result;
}

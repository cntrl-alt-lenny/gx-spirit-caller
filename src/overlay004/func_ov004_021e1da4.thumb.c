#pragma thumb on
#include "ov004_warp.h"
/* Sends a packet; the address is not used. */
int func_ov004_021e1da4(int socket, WarpSockaddr *unused, const void *data, int size) {
    return func_ov004_021e1db0(socket, data, size);
}

#pragma thumb on
#include "ov004_warp.h"
/* Sends a packet to everybody on the network. */
int func_ov004_021e1b9c(int socket, const void *data, int size) {
    WarpSockaddr to;
    u8 ownAddress[4];
    to.length = sizeof(to);
    to.family = 2;
    to.address = 0xffffffff;
    to.port = WARP_SWAP16(0xe601);
    func_0206e5fc(func_0206e100(), ownAddress);
    return func_ov004_021e1be0(socket, &to, ownAddress, data, size);
}

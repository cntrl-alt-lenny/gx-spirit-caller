#pragma thumb on
#include "ov004_warp.h"
/* Sends a packet. Returns -4 when that fails. */
int func_ov004_021e1df4(int socket, WarpSockaddr *to, u8 *ownAddress, const void *data, int size) {
    int result = func_0206eccc(socket, data, size, 0, to);
    if (result < 0) result = -4;
    return result;
}

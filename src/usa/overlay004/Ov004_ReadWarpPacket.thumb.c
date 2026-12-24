#pragma thumb on
#include "ov004_warp.h"

/* Takes the message out of a packet, if it is of the type wanted. Returns its
 * size, 0 if there is none. */
int Ov004_ReadWarpPacket(WarpPacket *packet, int type, u8 *out, const u8 *key) {
    int found;
    int size;
    u8 *message = Ov004_OpenWarpPacket(packet, &found, &size);

    if (message == 0) {
        return 0;
    }
    if (found != type) {
        return 0;
    }
    if (key != 0) {
        Ov004_UnwrapKey(out, message, size, key, 16);
        size -= 8;
    } else {
        memcpy(out, message, size);
    }
    return size;
}

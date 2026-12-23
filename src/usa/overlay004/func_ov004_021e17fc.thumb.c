#pragma thumb on
#include "ov004_warp.h"
/* Takes the message out of a packet, if it is of the type wanted. Returns its
 * size, 0 if there is none. */
int func_ov004_021e17fc(WarpPacket *packet, int type, u8 *out, const u8 *key) {
    int found;
    int size;
    u8 *message = func_ov004_021e1b20(packet, &found, &size);
    if (message == 0) return 0;
    if (found != type) return 0;
    if (key != 0) {
        func_ov004_021e09a0(out, message, size, key, 16);
        size -= 8;
    } else {
        func_020a7274(out, message, size);
    }
    return size;
}

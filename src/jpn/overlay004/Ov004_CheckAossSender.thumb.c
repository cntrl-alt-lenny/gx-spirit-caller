#pragma thumb on
#include "ov004_aoss.h"

/* Checks who an answer comes from: 0 when it is the access point already
 * answering, or command 0x1000 when the peer is unknown; 1 for a stranger; 2 for
 * an answer that comes too early. */
int Ov004_CheckAossSender(int command, AossId *id) {
    int result = 0;
    int i;
    int known = 0;

    for (i = 0; i < 6; i++) {
        if (gOv004_AossPeerId.mac[i] != 0) {
            known = 1;
            break;
        }
    }
    if (known) {
        if (Ov004_AossMemcmp(&gOv004_AossPeerId, id, 6)) {
            result = 1;
        }
    } else {
        if (command != 0x1000) {
            result = 2;
        }
    }
    return result;
}

#include "ov004_wifi.h"

void Ov004_HandleWhParentEnded(union WmEvent *event) {
    WirelessReply *arg = &event->reply;
    if (arg->error != 0) {
        Ov004_SetWhError(arg->error);
        return;
    }
    Ov004_SetWhState(RADIO_IDLE);
}

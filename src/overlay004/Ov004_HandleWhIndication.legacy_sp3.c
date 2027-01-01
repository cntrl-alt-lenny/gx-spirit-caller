#include "ov004_wifi.h"

void Ov004_HandleWhIndication(union WmEvent *event) {
    WirelessReply *msg = &event->reply;
    if (msg->error != 8) {
        return;
    }
    Ov004_SetWhState(RADIO_FAILED);
    OS_HaltForever();
}

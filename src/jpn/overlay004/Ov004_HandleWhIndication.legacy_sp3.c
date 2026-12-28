#include "ov004_wifi.h"

void Ov004_HandleWhIndication(union WmEvent *event) {
    WirelessReply *msg = &event->reply;
    if (msg->error != 8) {
        return;
    }
    Ov004_SetWhState(9);
    OS_HaltForever();
}

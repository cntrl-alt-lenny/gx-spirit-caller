#include "ov004_wifi.h"

void Ov004_HandleWhEnded(union WmEvent *event) {
    WirelessReply *result = &event->reply;
    if (result->error != 0) {
        Ov004_SetWhState(RADIO_FATAL);
    } else {
        Ov004_SetWhState(RADIO_STOPPED);
    }
}

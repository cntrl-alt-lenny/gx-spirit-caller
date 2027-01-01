#include "ov004_wifi.h"

void Ov004_HandleWhParentParamSet(union WmEvent *event) {
    WirelessReply *args = &event->reply;
    if (args->error != 0) {
        Ov004_SetWhError(args->error);
        Ov004_SetWhState(RADIO_FAILED);
        return;
    }
    if (gOv004_WhWork->prepareKey != 0) {
        if (Ov004_SetWhWepKey() == 0) {
            Ov004_SetWhState(RADIO_FAILED);
        }
        return;
    }
    if (Ov004_StartWhParent() == 0) {
        Ov004_SetWhState(RADIO_FAILED);
    }
}

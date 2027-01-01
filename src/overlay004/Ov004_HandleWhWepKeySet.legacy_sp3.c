#include "ov004_wifi.h"

void Ov004_HandleWhWepKeySet(WmEvent *event) {
    if (event->head.error != 0) {
        Ov004_SetWhError(event->head.error);
        Ov004_SetWhState(RADIO_FAILED);
        return;
    }
    if (Ov004_StartWhParent() == 0) {
        Ov004_SetWhState(RADIO_FAILED);
    }
}

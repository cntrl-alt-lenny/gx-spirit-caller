#include "ov004_wifi.h"

void Ov004_HandleWhReset(WmEvent *event) {
    if (event->head.error != 0) {
        Ov004_SetWhState(RADIO_FAILED);
        Ov004_SetWhError(event->head.error);
        return;
    }
    Ov004_SetWhState(RADIO_IDLE);
}

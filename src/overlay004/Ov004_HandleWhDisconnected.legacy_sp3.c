#include "ov004_wifi.h"

void Ov004_HandleWhDisconnected(WmEvent *arg) {
    if (arg->head.error != 0) {
        Ov004_SetWhError(arg->head.error);
        return;
    }
    Ov004_SetWhState(RADIO_IDLE);
}

#include "game/wireless_library.h"
#include "ov004_wifi.h"

void Ov004_HandleWhInitialized(WmEvent *event) {
    int error;

    if (event->head.error != 0) {
        Ov004_SetWhError(event->head.error);
        Ov004_SetWhState(RADIO_FATAL);
        return;
    }
    error = WM_SetIndCallback(Ov004_HandleWhIndication);
    if (error != 0) {
        Ov004_SetWhError(error);
        Ov004_SetWhState(RADIO_FATAL);
        return;
    }
    Ov004_SetWhState(RADIO_IDLE);
}

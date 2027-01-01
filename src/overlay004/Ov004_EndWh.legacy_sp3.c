#include "ov004_wifi.h"

int Ov004_EndWh(void) {
    if (gOv004_WhWork->phase != RADIO_IDLE) {
        OS_HaltForever();
    }
    Ov004_SetWhState(RADIO_WAITING);
    if (WM_End(Ov004_HandleWhEnded) == RADIO_ACCEPTED) {
        return 1;
    }
    Ov004_SetWhState(RADIO_FAILED);
    return 0;
}

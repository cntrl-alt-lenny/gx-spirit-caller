#include "ov004_wifi.h"

void Ov004_SetWhError(int value) {
    if (gOv004_WhWork->phase == RADIO_FAILED || gOv004_WhWork->phase == RADIO_FATAL) {
        return;
    }
    gOv004_WhWork->lastFailure = value;
}

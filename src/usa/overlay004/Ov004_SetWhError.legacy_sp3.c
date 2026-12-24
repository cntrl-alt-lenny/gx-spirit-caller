#include "ov004_wifi.h"

void Ov004_SetWhError(int value) {
    if (gOv004_WhWork->phase == 9 || gOv004_WhWork->phase == 10) {
        return;
    }
    gOv004_WhWork->lastFailure = value;
}

#include "../game/wm_operations.h"
#include "ov004_wifi.h"

void *Ov004_GetWhSharedData(int aid) {
    return WM_GetSharedDataAddress(&gOv004_WhWork->packets, &gOv004_WhWork->latest,
                                           aid);
}

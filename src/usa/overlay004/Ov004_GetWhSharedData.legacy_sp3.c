#include "ov004_wifi.h"

extern void *WM_GetSharedDataAddress(WmDataSharing *info, WmSharedSet *set, int bits);

void *Ov004_GetWhSharedData(int aid) {
    return WM_GetSharedDataAddress(&gOv004_WhWork->packets, &gOv004_WhWork->latest,
                                           aid);
}

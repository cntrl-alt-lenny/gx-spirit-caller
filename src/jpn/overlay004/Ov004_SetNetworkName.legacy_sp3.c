#include "ov004_wifi.h"

void Ov004_SetNetworkName(const void *src) {
    func_02094688(src, gOv004_Settings->current.data.ssid, 0x20);
    gOv004_Settings->current.data.status = 0;
}

#include "ov004_wifi.h"

void Ov004_GetNetworkName(void *dst) {
    func_02094688(gOv004_Settings->current.data.ssid, dst, 0x20);
}

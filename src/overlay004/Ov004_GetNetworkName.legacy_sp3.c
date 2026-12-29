#include "ov004_wifi.h"

void Ov004_GetNetworkName(void *dst) {
    MI_CpuCopyBytes(gOv004_Settings->current.data.ssid, dst, 0x20);
}

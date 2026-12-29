#include "../game/ov004_profile.h"
#include "ov004_wifi.h"

void Ov004_SetNetworkName(const void *src) {
    MI_CpuCopyBytes(src, gOv004_Settings->current.data.ssid, 0x20);
    gOv004_Settings->current.data.status = 0;
}

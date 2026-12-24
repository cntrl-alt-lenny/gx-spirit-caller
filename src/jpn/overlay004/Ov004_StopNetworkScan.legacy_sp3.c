#include "ov004_wifi.h"
#include <nitro/wm_state.h>

int Ov004_StopNetworkScan(void) {
    gOv004_NetworkSearch->stopped = 1;
    WM_ReadStatus((int *)&gOv004_NetworkSearch->status);
    if (gOv004_NetworkSearch->status.state != 2) {
        if (WM_Reset((void (*)(WirelessReply *))Ov004_HandleNetworkScan) != 2) {
            return 0;
        }
        do {
            WM_ReadStatus((int *)&gOv004_NetworkSearch->status);
        } while (gOv004_NetworkSearch->status.state != 2);
    }
    if (WM_End((void (*)(WirelessReply *))Ov004_HandleNetworkScan) != 2) {
        return 0;
    }
    return 1;
}

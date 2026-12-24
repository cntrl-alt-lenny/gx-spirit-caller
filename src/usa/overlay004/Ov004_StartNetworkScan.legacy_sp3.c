#include "ov004_wifi.h"
#include <nitro/wm_state.h>

extern const ScanRequest gOv004_NetworkScanParams;

int Ov004_StartNetworkScan(void) {
    AccessPointSearch *work;

    MIi_CpuClear16(0, gOv004_NetworkSearch->found, 0x348);
    if (WM_Initialize(gOv004_NetworkSearch, (void (*)(WirelessReply *))Ov004_HandleNetworkScan,
                      3) != 2) {
        return 0;
    }
    do {
        WM_ReadStatus(&gOv004_NetworkSearch->status);
        work = gOv004_NetworkSearch;
    } while (work->status.state != 2);

    work->scan = gOv004_NetworkScanParams;
    work->scan.scanMemory = work->scanMemory;
    gOv004_NetworkSearch->scan.scanPeriod = WM_GetDispersionScanPeriod();
    return Ov004_ScanNetworks() != 0;
}

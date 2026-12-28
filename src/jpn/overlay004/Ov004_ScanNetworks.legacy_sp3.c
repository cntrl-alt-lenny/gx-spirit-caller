#include "ov004_wifi.h"

int Ov004_ScanNetworks(void) {
    return WM_StartScanEx(Ov004_HandleNetworkScan,
        (struct WcmScanParam *)&gOv004_NetworkSearch->scan) == 2;
}

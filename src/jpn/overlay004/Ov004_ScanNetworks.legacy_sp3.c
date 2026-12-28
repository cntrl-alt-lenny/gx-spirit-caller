#include "ov004_wifi.h"

int Ov004_ScanNetworks(void) {
    return WM_StartScanEx((void (*)(union WmEvent *))Ov004_HandleNetworkScan,
        (struct WcmScanParam *)&gOv004_NetworkSearch->scan) == 2;
}

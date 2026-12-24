#include "ov004_wifi.h"

extern int WM_StartScanEx(void (*callback)(ScanResults *), ScanRequest *msg);

int Ov004_ScanNetworks(void) {
    return WM_StartScanEx(Ov004_HandleNetworkScan, &gOv004_NetworkSearch->scan) == 2;
}

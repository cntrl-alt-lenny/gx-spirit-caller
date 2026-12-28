#include "ov004_wifi.h"

/* Callback for the wireless scan. */
void Ov004_HandleNetworkScan(union WmEvent *event) {
    ScanResults *result = &event->networks;
    if (result->error != 0) {
        return;
    }
    if (gOv004_NetworkSearch->stopped != 0) {
        return;
    }
    if (result->operation != 0x26) {
        return;
    }

    switch (result->state) {
    case 5:
        Ov004_CollectNetworks(result);
        Ov004_ScanNetworks();
        break;
    case 4:
        Ov004_ScanNetworks();
        break;
    default:
        OS_HaltForever();
        break;
    }
}

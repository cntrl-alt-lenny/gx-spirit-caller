#include "ov004_wifi.h"

/* Wireless callback for the search; restarts the scan. */
void Ov004_HandleUsbScan(union WmEvent *event) {
    WirelessReply *arg = &event->reply;
    ScanResults *result = &event->networks;
    if (arg->error != 0) {
        return;
    }

    if (gOv004_UsbSearch->state != 0) {
        if (arg->operation == 2) {
            gOv004_UsbSearch->state = 2;
        }
        return;
    }

    if (arg->operation != 0x26) {
        return;
    }

    switch (arg->state) {
    case 5:
        if (gOv004_UsbSearch->closed != 0) {
            Ov004_DetectUsbRegistration(result);
        } else {
            Ov004_CollectUsbConnectors(result);
        }
        Ov004_ScanUsbConnectors();
        break;
    case 4:
        Ov004_ScanUsbConnectors();
        break;
    default:
        OS_HaltForever();
        break;
    }
}

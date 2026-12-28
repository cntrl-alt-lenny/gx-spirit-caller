#include "ov004_wifi.h"

/* Starts to scan; FALSE if the driver refused. */
BOOL Ov004_ScanUsbConnectors(void) {
    return WM_StartScanEx((void (*)(union WmEvent *))Ov004_HandleUsbScan,
        (struct WcmScanParam *)&gOv004_UsbSearch->scan) == RADIO_ACCEPTED;
}

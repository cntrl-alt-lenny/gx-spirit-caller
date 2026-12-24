#include "ov004_wifi.h"

extern int WM_StartScanEx(void (*callback)(WirelessReply *), ScanRequest *param);

/* Starts to scan; FALSE if the driver refused. */
BOOL Ov004_ScanUsbConnectors(void) {
    return WM_StartScanEx(Ov004_HandleUsbScan, &gOv004_UsbSearch->scan) == RADIO_ACCEPTED;
}

#include "../ov004_wifi.h"

const UiMacAddress gOv004_NoUsbConnectorMac = {{0, 0, 0, 0, 0, 0}};
/* StartUsbSearch copies these eight bytes into the SSID before filling in the owner name. */
const UsbConnectorId gOv004_UsbConnectorName = {"NWCUSBAP"};
/* The 32-byte SSID is filled after copying the template. */
const ScanRequest gOv004_UsbScanParams = {
    0, 1024, 0x3fff, 0, {0xff, 0xff, 0xff, 0xff, 0xff, 0xff},
    2, 32, {0}, 8,
};

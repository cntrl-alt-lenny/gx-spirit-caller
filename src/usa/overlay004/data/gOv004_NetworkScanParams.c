#include "../ov004_wifi.h"

/* Scan all channels in the mask with a wildcard BSSID and no SSID filter. */
const ScanRequest gOv004_NetworkScanParams = {
    0, 1024, 0x3fff, 0, {0xff, 0xff, 0xff, 0xff, 0xff, 0xff},
    0, 0, {0}, 0,
};

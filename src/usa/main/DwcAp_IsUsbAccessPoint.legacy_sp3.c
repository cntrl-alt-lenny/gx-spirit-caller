/* DwcAp_IsUsbAccessPoint: return !memcmp(a0, gDwcApUsbAccessPointName, 8). legacy_sp3 tier (1.2/sp4). */
#include "../game/dwc_ap_scan.h"
#include <runtime/string.h>

extern char gDwcApUsbAccessPointName[];

int DwcAp_IsUsbAccessPoint(unsigned char *ssid) {
    return memcmp(ssid, gDwcApUsbAccessPointName, 8) == 0;
}

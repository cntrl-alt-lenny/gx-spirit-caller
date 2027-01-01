/* Does this network name begin like that of the USB connector? */
#include "game/dwc_service_data.h"
#include "game/dwc_ap_scan.h"
#include <runtime/string.h>

int DwcAp_IsUsbAccessPoint(unsigned char *ssid) {
    return memcmp(ssid, gDwcApUsbAccessPointName, 8) == 0;
}

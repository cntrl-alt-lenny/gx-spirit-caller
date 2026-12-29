#include "../game/dwc_service_data.h"
#include "../game/dwc_ap.h"
#include <runtime/string.h>

int DwcAp_HasShapMarker(unsigned char *ssid) {
    unsigned char decoded[28];

    DwcAp_DecodeShapData(ssid, decoded);
    return memcmp(decoded, gDwcApShapMarker, 8) == 0;
}

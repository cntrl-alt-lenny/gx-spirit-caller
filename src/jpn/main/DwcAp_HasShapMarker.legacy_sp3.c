#include "../game/dwc_ap.h"
#include <runtime/string.h>

extern char gDwcApShapMarker[];

int DwcAp_HasShapMarker(unsigned char *ssid) {
    unsigned char decoded[28];

    DwcAp_DecodeShapData(ssid, decoded);
    return memcmp(decoded, gDwcApShapMarker, 8) == 0;
}

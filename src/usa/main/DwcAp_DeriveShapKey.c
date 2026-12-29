#include "../game/dwc_ap.h"

void DwcAp_DeriveShapKey(void *ssid, void *key) {
    unsigned char decoded[24];

    DwcAp_DecodeShapData(ssid, decoded);
    DwcAp_CopyDigestSlice(decoded, key);
}

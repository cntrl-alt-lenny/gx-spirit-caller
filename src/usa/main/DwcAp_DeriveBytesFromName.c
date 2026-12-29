#include "../game/dwc_ap.h"

void DwcAp_DeriveBytesFromName(void *ssid, void *key) {
    DwcAp_DecodeKeyBytes((unsigned char *)ssid + 12, key);
}

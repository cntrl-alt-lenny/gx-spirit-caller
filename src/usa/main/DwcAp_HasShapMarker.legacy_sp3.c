#include <runtime/string.h>

extern void DwcAp_DecodeShapData(void *in, unsigned char *out);
extern char gDwcApShapMarker[];

int DwcAp_HasShapMarker(unsigned char *ssid) {
    unsigned char decoded[28];

    DwcAp_DecodeShapData(ssid, decoded);
    return memcmp(decoded, gDwcApShapMarker, 8) == 0;
}

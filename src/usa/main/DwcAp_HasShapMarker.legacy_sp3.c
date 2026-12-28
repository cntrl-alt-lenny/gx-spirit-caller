#include <runtime/string.h>

extern void DwcAp_DecodeShapData(void *in, unsigned char *out);
extern char gDwcApShapMarker[];

int DwcAp_HasShapMarker(unsigned char *arg0) {
    unsigned char local[0x1c];
    DwcAp_DecodeShapData(arg0, local);
    return memcmp(local, gDwcApShapMarker, 8) == 0;
}

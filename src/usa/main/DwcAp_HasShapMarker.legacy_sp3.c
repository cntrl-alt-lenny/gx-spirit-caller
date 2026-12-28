#include <runtime/string.h>

extern void DwcAp_DecodeShapData(int in, void *out);
extern char gDwcApShapMarker[];

int DwcAp_HasShapMarker(int arg0) {
    char local[0x1c];
    DwcAp_DecodeShapData(arg0, local);
    return memcmp(local, gDwcApShapMarker, 8) == 0;
}

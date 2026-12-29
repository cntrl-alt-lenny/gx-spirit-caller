#include "../game/dwc_service_data.h"
#include <runtime/string.h>

extern void DwcAp_DecodeShapData(void *in, unsigned char *out);
extern void MI_CpuCopyBytes(void *src, void *dst, int n);

void DwcAp_CopyShapPayload(void *in, void *out) {
    unsigned char buf[0x18];

    DwcAp_DecodeShapData(in, buf);
    if (memcmp(buf, gDwcApShapMarker, 8) != 0) {
        return;
    }
    MI_CpuCopyBytes(buf + 8, out, 10);
}

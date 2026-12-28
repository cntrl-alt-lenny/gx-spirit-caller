#include <runtime/string.h>

extern char gDwcApShapMarker[];
extern void DwcAp_DecodeShapData(void *in, unsigned char *out);
extern void func_02094688(void *src, void *dst, int n);

void DwcAp_CopyShapPayload(void *in, void *out) {
    unsigned char buf[0x18];

    DwcAp_DecodeShapData(in, buf);
    if (memcmp(buf, gDwcApShapMarker, 8) != 0) {
        return;
    }
    func_02094688(buf + 8, out, 10);
}

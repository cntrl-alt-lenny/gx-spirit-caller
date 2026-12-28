#include "../game/dwc_session.h"

extern void *DwcAp_GetWorkBlock(int sel);
extern int DwcAp_IsUsbAccessPoint(unsigned char *a0);
extern int DwcAp_HasShapMarker(unsigned char *arg0);

static inline int IsFlag10_0203d2e8(DwcApFound *rec) {
    unsigned char bit = (rec->flags >> 4) & 1;

    return bit;
}

int DwcAp_GetUsbOrShapKind(DwcApFound *rec) {
    DwcApWork *g = DwcAp_GetWorkBlock(0x10);

    if ((g->unkA == 0 || g->unkA == 4) && IsFlag10_0203d2e8(rec) == 1) {
        if (DwcAp_IsUsbAccessPoint(rec->ssid) == 1) {
            return 6;
        }
    }
    if ((g->unkA == 0 || g->unkA == 5) && IsFlag10_0203d2e8(rec) == 1) {
        if (DwcAp_HasShapMarker(rec->ssid) == 1) {
            return 7;
        }
    }
    return -1;
}

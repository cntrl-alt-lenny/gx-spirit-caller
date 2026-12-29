enum {
    DWC_AP_USB = 6,
    DWC_AP_SHAP,
    DWC_AP_FREE_SPOT,
    DWC_AP_WAYPORT,
    DWC_AP_WFC
};

#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"
#include "../game/dwc_session.h"

static inline int IsFlag10_0203d2e8(DwcApFound *rec) {
    unsigned char bit = (rec->flags >> 4) & 1;

    return bit;
}

int DwcAp_GetUsbOrShapKind(DwcApFound *rec) {
    DwcApWork *work = DwcAp_GetWorkBlock(0x10);

    if ((work->unkA == 0 || work->unkA == 4) && IsFlag10_0203d2e8(rec) == 1) {
        if (DwcAp_IsUsbAccessPoint(rec->ssid) == 1) {
            return DWC_AP_USB;
        }
    }
    if ((work->unkA == 0 || work->unkA == 5) && IsFlag10_0203d2e8(rec) == 1) {
        if (DwcAp_HasShapMarker(rec->ssid) == 1) {
            return DWC_AP_SHAP;
        }
    }
    return -1;
}

#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"
#include "../game/dwc_session.h"

static inline int IsFlag10_0203d298(DwcApFound *rec) {
    unsigned char bit = (rec->flags >> 4) & 1;

    return bit;
}

int DwcAp_GetUsbOrShapKind(DwcApFound *rec) {
    DwcApWork *work = DwcAp_GetWorkBlock(0x10);

    if ((work->networkFilter == 0 || work->networkFilter == 4) && IsFlag10_0203d298(rec) == 1) {
        if (DwcAp_IsUsbAccessPoint(rec->ssid) == 1) {
            return DWC_AP_USB;
        }
    }
    if ((work->networkFilter == 0 || work->networkFilter == 5) && IsFlag10_0203d298(rec) == 1) {
        if (DwcAp_HasShapMarker(rec->ssid) == 1) {
            return DWC_AP_SHAP;
        }
    }
    return -1;
}

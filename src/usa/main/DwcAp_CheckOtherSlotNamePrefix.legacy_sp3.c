enum {
    DWC_AP_USB = 6,
    DWC_AP_SHAP,
    DWC_AP_FREE_SPOT,
    DWC_AP_WAYPORT,
    DWC_AP_WFC
};

#include "../game/dwc_ap_scan.h"
#include <runtime/string_compare.h>

#include "../game/dwc_ap_blocks.h"

/* strncmp starts at each BSSID and stops at a zero byte or the other SSID's length. */
int DwcAp_CheckOtherSlotNamePrefix(void) {
    DwcApWork *work;
    unsigned char *bssid;
    unsigned char i;
    unsigned int joinIndex;
    unsigned int count;
    unsigned char (*bssids)[sizeof(DwcApFound)];

    work = gDwcApSearch;
    joinIndex = work->joinIndex;
    bssids = (void *)work->found[0].bssid;
    bssid = bssids[joinIndex];
    if (work->networkKind >= DWC_AP_USB) {
        return 1;
    }
    count = work->foundCount;
    for (i = 0; i < count; i++) {
        if (i != joinIndex && work->foundState[i].kind < DWC_AP_USB) {
            if (strncmp(bssid, bssids[i], work->found[i].ssidLength) == 0) {
                return 2;
            }
        }
    }
    return 1;
}

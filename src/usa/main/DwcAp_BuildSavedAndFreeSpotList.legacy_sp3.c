enum {
    DWC_AP_USB = 6,
    DWC_AP_SHAP,
    DWC_AP_FREE_SPOT,
    DWC_AP_WAYPORT,
    DWC_AP_WFC
};

#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"
#include "../game/network_tables.h"
#include "../game/dwc_session.h"

unsigned char DwcAp_BuildSavedAndFreeSpotList(DwcApWork *work) {
    DwcApCandidate *out = work->candidates;
    unsigned char count = DwcAp_CollectSavedNetworks(work);

    out += count;

    if (work->unkA == 0 || work->unkA == 6) {
        MI_CpuCopyBytes(gDwcApFreeSpotName, out->ssid, 8);
        out->ssidLength = 8;
        out->kind = DWC_AP_FREE_SPOT;
        count++;
    }
    return count;
}

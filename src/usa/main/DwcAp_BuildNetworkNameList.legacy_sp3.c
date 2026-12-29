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
#include "../game/network_text.h"

typedef unsigned char u8;
#include "../game/dwc_session.h"

int DwcAp_BuildNetworkNameList(DwcApWork *work) {
    int count;
    DwcApCandidate *out = work->candidates;
    count = DwcAp_CollectSavedNetworks(work);
    out += count;
    if (work->unkA == 0 || work->unkA == 4) {
        MI_CpuCopyBytes(gDwcApUsbNetworkName, out->ssid, 8);
        out->ssidLength = 8;
        out->kind = DWC_AP_USB;
        count = (u8)(count + 1);
        out++;
    }
    if (work->unkA == 0 || work->unkA == 7) {
        MI_CpuCopyBytes(gDwcApWayportNetworkName, out->ssid, 8);
        out->ssidLength = 8;
        out->kind = DWC_AP_WAYPORT;
        count = (u8)(count + 1);
        out++;
    }
    if (work->unkA == 0 || work->unkA == 8) {
        MI_CpuCopyBytes(gDwcApWfcNetworkName, out->ssid, 11);
        out->ssidLength = 11;
        out->kind = DWC_AP_WFC;
        count = (u8)(count + 1);
    }
    return count;
}


#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"
#include "../game/network_tables.h"
#include "../game/dwc_session.h"

unsigned char DwcAp_BuildSavedAndFreeSpotList(DwcApWork *work) {
    DwcApCandidate *out = work->candidates;
    unsigned char count = DwcAp_CollectSavedNetworks(work);

    out += count;

    if (work->networkFilter == 0 || work->networkFilter == 6) {
        MI_CpuCopyBytes(gDwcApFreeSpotName, out->ssid, 8);
        out->ssidLength = 8;
        out->kind = DWC_AP_FREE_SPOT;
        count++;
    }
    return count;
}

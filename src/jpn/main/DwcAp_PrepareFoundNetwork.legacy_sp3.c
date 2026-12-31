#include "../game/dwc_ap_scan.h"
#include <nitro/mi.h>

#include "../game/dwc_session.h"

static inline int flag(DwcApFound *network) {
    int bit = (network->flags >> 4) & 1;
    return bit;
}
/* Reject a key setting that disagrees with the privacy bit. With a key, also reject USB
 * networks whose SSID has a zero at index 9. */
int DwcAp_PrepareFoundNetwork(DwcApWork *work) {
    DwcApFound *network = &work->found[work->joinIndex];
    work->networkKind = DwcAp_NextMatchingNetworkKind(work);
    MI_CpuFill8(&work->wep, 0, sizeof(work->wep));
    if (DwcAp_FillOptionsForNetworkKind(work, work->networkKind, &work->wep)) {
        work->useConnectOption40000 = 1;
        if (flag(network) == 0) {
            work->foundState[work->joinIndex].result = 3;
            return 9;
        }
        if (work->networkKind == DWC_AP_USB && network->ssid[9] == 0) {
            work->foundState[work->joinIndex].result = 3;
            return 9;
        }
    } else {
        work->useConnectOption40000 = 0;
        if (flag(network) == 1) {
            work->foundState[work->joinIndex].result = 3;
            return 9;
        }
    }
    work->attemptIndex = 0;
    work->connectFailure = 0;
    return 8;
}


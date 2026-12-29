#include "../game/dwc_ap_scan.h"
#include "../game/dwc_session.h"

int DwcAp_PrepareScanListOrRetry(DwcApWork *g) {
    if (g->channelMask != 0 && DwcAp_BuildScanList(2) != 0) {
        g->channel = DwcAp_GetNthSeenChannelIndex(0);
        return 5;
    }
    if (g->retries >= 1) {
        return 6;
    }
    return DwcAp_StartSearchRound(g);
}

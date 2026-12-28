#include "../game/dwc_session.h"

extern int DwcAp_BuildScanList(int a0);
extern signed char DwcAp_GetNthSeenChannelIndex(int k);
extern int DwcAp_StartSearchRound(DwcApWork *work);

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

#include "../game/dwc_ap_scan.h"
#include "../game/dwc_session.h"

int DwcAp_AdvanceSearch(DwcApWork *g, int state) {
    switch (state) {
    case 3:
        if (g->foundCount != 0 || g->channelMask != 0) {
            if (DwcAp_BuildScanList(1) != 0) {
                state = 4;
            } else {
                state = DwcAp_PrepareScanListOrRetry(g);
            }
        } else {
            if (g->retries >= 1) {
                state = 6;
            } else {
                state = DwcAp_StartSearchRound(g);
            }
        }
        break;
    case 4:
        state = DwcAp_PrepareScanListOrRetry(g);
        break;
    case 5:
        if (g->retries >= 1) {
            state = 6;
        } else {
            state = DwcAp_StartSearchRound(g);
        }
        break;
    }
    DwcAp_StartSearchForState(state);
    return state;
}

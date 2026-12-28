#include "../game/dwc_session.h"

extern int DwcAp_BuildScanList(int a0);

int DwcAp_StartSearchRound(DwcApWork *g) {
    g->unkd14[1] = 0;
    g->retries = g->retries + 1;
    DwcAp_BuildScanList(0);
    g->channel = 1;
    return 3;
}

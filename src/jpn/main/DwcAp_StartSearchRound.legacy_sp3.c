#include "../game/dwc_session.h"

extern int DwcAp_BuildScanList(int kind);

int DwcAp_StartSearchRound(DwcApWork *work) {
    work->unkd14[1] = 0;
    work->retries = work->retries + 1;
    DwcAp_BuildScanList(0);
    work->channel = 1;
    return 3;
}

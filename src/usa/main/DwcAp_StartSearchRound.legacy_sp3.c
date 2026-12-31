#include "../game/dwc_ap_scan.h"
#include "../game/dwc_session.h"

int DwcAp_StartSearchRound(DwcApWork *work) {
    work->attemptIndex = 0;
    work->retries = work->retries + 1;
    DwcAp_BuildScanList(0);
    work->channel = 1;
    return 3;
}

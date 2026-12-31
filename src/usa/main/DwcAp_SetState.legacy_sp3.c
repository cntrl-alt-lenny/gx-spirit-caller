#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"
#include "../game/dwc_session.h"

void DwcAp_SetState(unsigned char level) {
    DwcApContext *p = DwcAp_GetWorkBlock(0x1);
    DwcApWork *g = DwcAp_GetWorkBlock(0x10);

    p->currentState = level;
    if (level >= 0x10) {
        return;
    }
    if (level > p->highestState) {
        p->highestState = level;
        if (level > 7) {
            p->networkKind = DwcAp_NormaliseNetworkKind(g->networkKind);
            p->networkResult = g->foundState[g->joinIndex].result;
        }
    }
}

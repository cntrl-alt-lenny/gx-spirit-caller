#include "../game/dwc_session.h"
#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"
#include "../game/wireless_scan.h"
#include <nitro/wcm.h>

int DwcAp_StepRadioCleanup(void) {
    DwcApWork *g = DwcAp_GetWorkBlock(0x10);
    unsigned int r = 9;

    switch (WCM_GetPhase()) {
    case 3:
        r = g->searchStateAtSelection;
        if (g->hasMoreMatches == 1) {
            g->foundState[g->joinIndex].result = 0;
            r = 7;
        } else if (r >= 3 && r <= 5) {
            DwcAp_StartSearchForState(r);
        }
        break;
    case 6:
        WCM_EndSearchAsync();
        break;
    case 9:
        WCM_DisconnectAsync();
        break;
    case 12:
        WCM_TerminateAsync();
        DwcAp_RecordError(4);
        r = 0x11;
        break;
    case 11:
        DwcAp_RecordError(0);
        r = 0x11;
        break;
    }
    return r;
}

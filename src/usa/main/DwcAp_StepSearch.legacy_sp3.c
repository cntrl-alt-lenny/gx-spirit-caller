#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"
#include <nitro/wcm.h>
#include "../game/dwc_session.h"

int DwcAp_StepSearch(void) {
    DwcApWork *work = DwcAp_GetWorkBlock(0x10);
    int state = DwcAp_GetState();
    int phase = WCM_GetPhase();
    int result;

    if (state == 2 && phase == 3) {
        result = DwcAp_StartFirstSearch(work);
    } else if (state == 6) {
        result = DwcAp_SelectCandidate(work, state);
    } else if (phase != 3 && phase != 6) {
        result = state;
    } else {
        result = DwcAp_SelectCandidate(work, state);
        if (result != 7) {
            if (result == 3) {
                result = DwcAp_SearchNextChannel(work);
            } else if (result == 4) {
                result = DwcAp_RunFoundApSearch(work);
            } else if (result == 5) {
                result = DwcAp_UpdateSlotSearch(work);
            }
        }
    }
    return result;
}

#include "../game/dwc_match.h"

extern int DwcMatch_CheckBrowserResult(int result);

/* Goes to the host moveProfileId, or starts over without one. Returns 0, or the error. */
int DwcMatch_RetryMatch(void) {
    int result;

    DWC_MATCH->isReserved = 0;
    DWC_MATCH->reservedProfileId = 0;
    DWC_MATCH->closeState = 0;

    if (DWC_MATCH->moveProfileId != 0) {
        if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY) {
            DwcMatch_SetState(DWC_STATE_SEARCH);
            result = DwcMatch_QueryServers(0);
            if (DwcMatch_CheckBrowserResult(result) != 0) {
                return result;
            }
        } else if (DWC_MATCH->matchType == DWC_MATCH_FRIENDS) {
            DwcMatch_SetState(DWC_STATE_RESERVE);
            result = DwcMatch_RequestMatch(DWC_MATCH->moveProfileId, 0);
            if (DwcMatch_CheckCommandResult(result) != 0) {
                return result;
            }
        }
    } else {
        DwcMatch_CancelOrRestartMatch(1);
    }
    return 0;
}

#include "game/dwc_search.h"
#include <nitro/os_time.h>

#include "game/dwc_match.h"
#include "game/dwc_errors.h"

/* Forgets the player asked for a match and looks for another one; a joining player fails instead.
 * `arg` is the profile id of the last one, for DwcMatch_RequestNextFriendMatch. Returns 0 after an
 * error, else 1. */
int DwcMatch_RetrySearch(void *arg) {
    DwcMatchWork *work;

    DWC_MATCH->moveProfileId = 0;
    DWC_MATCH->requestProfileId = 0;
    DWC_MATCH->waitCount = 0;
    work = DWC_MATCH;
    work->replyTick = OS_GetTick();

    if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY) {
        DwcMatch_SetState(DWC_STATE_SEARCH);
        if (DwcMatch_CheckBrowserResult(DwcMatch_QueryServers(0)) != 0) {
            return 0;
        }
    } else if (DWC_MATCH->matchType == DWC_MATCH_FRIENDS) {
        if (DwcMatch_CheckCommandResult(DwcMatch_RequestNextFriendMatch(0, 0, (int)arg)) != 0) {
            return 0;
        }
    } else if (DWC_MATCH->matchType == DWC_MATCH_JOIN) {
        DwcMatch_Fail(DWC_ERROR_NETWORK, -80410);
        return 0;
    }
    return 1;
}

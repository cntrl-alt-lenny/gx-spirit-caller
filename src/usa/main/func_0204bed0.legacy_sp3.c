#include "../game/dwc_match.h"

extern int DwcFriends_FindFriendIndex(int profileId);
extern int DwcMatch_CheckBrowserResult(int result);

/* `action` 0: finishes a cancellation. Else resets the match with it as the mode; then a host or
 * a joining player reports the match as cancelled, and with 1 the other types search again. */
void DwcMatch_CancelOrRestartMatch(int action) {
    int isSelf;
    DwcMatchWork *work;
    int friendIndex;

    if (action == 0) {
        DwcMatch_FinishCancellation();
        return;
    }
    DwcMatch_ResetMatch(action);
    if (DWC_MATCH->matchType == DWC_MATCH_HOST || DWC_MATCH->matchType == DWC_MATCH_JOIN) {
        isSelf = DWC_MATCH->subjectProfileId == 0;
        work = DWC_MATCH;
        friendIndex = DwcFriends_FindFriendIndex(DWC_MATCH->subjectProfileId);
        work->matchedCallback(0, 1, isSelf, 0, friendIndex, DWC_MATCH->matchedArg);
        return;
    }
    if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY) {
        if (action != 1) {
            return;
        }
        if (DwcMatch_CheckBrowserResult(DwcMatch_QueryServers(0)) != 0) {
            return;
        }
    } else {
        if (DWC_MATCH->matchType != DWC_MATCH_FRIENDS) {
            return;
        }
        if (action != 1) {
            return;
        }
        DwcMatch_RequestNextFriendMatch(0, 0, 0);
    }
}

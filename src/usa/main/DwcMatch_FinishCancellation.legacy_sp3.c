#include "../game/dwc_match.h"

extern int DwcFriends_SetPresence(int status, char *statusString, char *locationString);
extern int DwcMatch_CheckGpResult(int result);
extern int DwcFriends_FindFriendIndex(int profileId);
extern unsigned int gDwcEmptyStatusText[1]; /* a zero word: an empty text */

/* Goes back online, ends the search and reports the matching as cancelled. */
void DwcMatch_FinishCancellation(void) {
    int cancellerIsHost;
    int self;
    DwcMatchWork *work;
    int friendIndex;

    if (DwcMatch_CheckGpResult(DwcFriends_SetPresence(1, (char *)gDwcEmptyStatusText, 0)) != 0) {
        return;
    }
    DwcMatch_StopSearch();
    if (DWC_MATCH->subjectProfileId != 0) {
        cancellerIsHost = 1;
    } else if (DWC_MATCH->matchType == DWC_MATCH_HOST) {
        cancellerIsHost = 1;
    } else {
        cancellerIsHost = 0;
    }
    self = DWC_MATCH->subjectProfileId == 0;
    work = DWC_MATCH;
    friendIndex = DwcFriends_FindFriendIndex(DWC_MATCH->subjectProfileId);
    work->matchedCallback(0, 1, self, cancellerIsHost, friendIndex, DWC_MATCH->matchedArg);
    DWC_MATCH->isCancelling = 0;
}

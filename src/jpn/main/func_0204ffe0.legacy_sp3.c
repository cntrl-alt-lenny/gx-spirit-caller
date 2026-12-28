#include "../game/dwc_match.h"

extern void Dwc_SetError(int kind, int detail);
extern int DwcFriends_SetPresence(int status, char *statusString, char *locationString);
extern int DwcFriends_FindFriendIndex(int profileId);
extern unsigned int gDwcEmptyStatusText[1]; /* a zero word: an empty text */

/* Ends the matching with an error: closes the peers, records it and tells the game. */
void DwcMatch_Fail(int kind, int detail) {
    int isHost;
    int self;
    DwcMatchWork *work;
    int friendIndex;

    if (DWC_MATCH == 0) {
        return;
    }
    if (kind == 0) {
        return;
    }
    DwcMatch_CloseAllPeers();
    Dwc_SetError(kind, detail);
    DwcFriends_SetPresence(1, (char *)gDwcEmptyStatusText, 0);
    isHost = DWC_MATCH->matchType == DWC_MATCH_HOST ? 1 : 0;
    self = DWC_MATCH->subjectProfileId == 0 ? 1 : 0;
    work = DWC_MATCH;
    friendIndex = DwcFriends_FindFriendIndex(DWC_MATCH->subjectProfileId);
    work->matchedCallback(kind, 0, self, isHost, friendIndex, DWC_MATCH->matchedArg);
    DwcMatch_StopSearch();
}

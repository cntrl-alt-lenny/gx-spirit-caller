#include "../game/dwc_match.h"

extern int Dwc_HasError(void);
extern int Dwc_GetSessionState(void);

/* A host takes no more players than it has. This is published, and `callback` is run after the try
 * even if it failed: at once if the host is waiting, else when it next is. Returns 0 if this
 * console is not a host in a match, or after an error. */
int DwcMatch_CloseHostToNewPlayers(DwcClosedCallback callback, void *arg) {
    if (Dwc_HasError() != 0 || DWC_MATCH == 0 || DWC_MATCH->matchType != DWC_MATCH_HOST ||
        (Dwc_GetSessionState() != DWC_SESSION_MATCHING &&
         Dwc_GetSessionState() != DWC_SESSION_MATCHED)) {
        return 0;
    }

    if (DWC_MATCH->state == DWC_STATE_HOSTING) {
        DwcMatchWork *work = DWC_MATCH;
        work->maxMembers = DWC_MATCH->peerCount;
        DwcMatch_PublishHostCapacity();
        if (callback != 0) {
            callback(arg);
        }
    } else {
        DWC_MATCH->closedCallback = callback;
        DWC_MATCH->closedArg = arg;
        DWC_MATCH->closeRequested = 1;
    }
    return 1;
}

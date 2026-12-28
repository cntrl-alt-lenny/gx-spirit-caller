#include "../game/dwc_session.h"

extern int Dwc_MakePlayerMask(unsigned char *playerIds, int count);
extern void DwcMatch_RecountPeers(void);
extern void DwcMatch_ResetReportedCounts(void);

/* The result of the matching (DwcMatchedCallback): brings the session's state and this player's
 * number up to date and passes the result on. */
void Dwc_HandleMatchResult(int error, int isCancelled, int isSelf, int isHost, int friendIndex,
                           void *unused) {
    int i;

    if (error == 0 && isCancelled != 0) {
        if (gDwcControl->match.state == DWC_MATCH_STATE_IDLE) {
            DwcMatch_ResetReportedCounts();
            Dwc_SetSessionState(DWC_SESSION_ONLINE);
        }
    } else if (error == 0) {
        Dwc_SetSessionState(DWC_SESSION_MATCHED);
        for (i = 0; i <= gDwcControl->match.peerCount; i++) {
            if (gDwcControl->profileId == gDwcControl->match.peerIds[i]) {
                gDwcControl->playerId = gDwcControl->match.playerIds[i];
                break;
            }
        }
    }
    gDwcControl->match.playerMask =
        Dwc_MakePlayerMask(gDwcControl->match.playerIds, gDwcControl->match.peerCount + 1);
    DwcMatch_RecountPeers();
    if (gDwcControl->match.type == DWC_MATCH_HOST || gDwcControl->match.type == DWC_MATCH_JOIN) {
        gDwcControl->friendMatchCallback(error, isCancelled, isSelf, isHost, friendIndex,
                                         gDwcControl->friendMatchArg);
    } else {
        gDwcControl->matchCallback(error, isCancelled, gDwcControl->matchArg);
    }
    /* The game's callback can have ended the session. */
    if (error != 0 && gDwcControl != 0 && gDwcControl->state == DWC_SESSION_MATCHING) {
        Dwc_SetSessionState(DWC_SESSION_ONLINE);
    }
}

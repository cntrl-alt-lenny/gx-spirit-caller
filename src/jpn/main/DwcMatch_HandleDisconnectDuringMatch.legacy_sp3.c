#include <nitro/os_time.h>

#include "../game/dwc_match.h"

extern int Dwc_GetSessionState(void);
struct Gt2Socket;
extern void Gt2_CloseAllConnections(struct Gt2Socket *socket);
extern void GsNat_CancelNegotiation(int cookie);

/* A connection closed while matching. Returns 0 outside of matching, else 1. A host does nothing
 * here. The others fail on `error`; without one, and unless this console is cancelling or closing
 * on purpose, they close the rest first. With no peer left a join fails, and a search goes to the
 * next host or starts over. */
int DwcMatch_HandleDisconnectDuringMatch(int error, int detail, int unused) {
    if (Dwc_GetSessionState() != DWC_SESSION_MATCHING) return 0;
    if (DWC_MATCH->matchType == DWC_MATCH_HOST) return 1;
    if (error != 0) {
        DwcMatch_Fail(error, detail - 80000);
        return 1;
    }
    DWC_MATCH->playerIds[0] = 0;
    if (DWC_MATCH->isCancelling == 1 || DWC_MATCH->closeState == 1 ||
        DWC_MATCH->closeState == 2) {
        return 1;
    }
    if (DWC_MATCH->nat.cookie != 0) {
        GsNat_CancelNegotiation(DWC_MATCH->nat.cookie);
        DWC_MATCH->nat.cookie = 0;
    }
    if (DWC_MATCH->peerCount != 0) {
        if (DWC_MATCH->closeState == 0) {
            DWC_MATCH->closeState = 3;
            Gt2_CloseAllConnections(*DWC_MATCH->socket);
        }
    } else if (DWC_MATCH->matchType == DWC_MATCH_JOIN) {
        DwcMatch_Fail(6, -80430);
    } else if (DWC_MATCH->moveProfileId != 0) {
        DwcMatch_RetryMatch();
    } else if (DWC_MATCH->state == DWC_STATE_WAIT_HOST) {
        DwcMatchWork *work;

        DwcMatch_SetState(DWC_STATE_RESTART_WAIT);
        work = DWC_MATCH;
        work->restartTick = OS_GetTick();
    } else {
        DwcMatch_CancelOrRestartMatch(1);
    }
    return 1;
}

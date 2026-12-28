#include <nitro/os_time.h>

#include "../game/dwc_match.h"

extern void GsNat_CancelNegotiation(int cookie);
extern void GsReport_ReportStateChange(struct GsReport *report);

/* Gives up on the peer `profileId` that was on its way in, and goes back to what the match type
 * was doing; a host first has the others drop it. Returns 0 when the matching has failed. */
int DwcMatch_RecoverPeerFailure(int profileId) {
    int isHostSide;
    DwcMatchWork *work;
    int i;

    if (DWC_MATCH->isReserved != 0 && DWC_MATCH->reservedProfileId == DWC_MATCH->ownProfileId) {
        isHostSide = 0;
    } else {
        isHostSide = 1;
    }
    if (isHostSide != 0) {
        DWC_MATCH->isReserved = 0;
        DWC_MATCH->reservedProfileId = 0;
        GsReport_ReportStateChange(DWC_MATCH->report);
    }
    if (DWC_MATCH->peerCount < DWC_MATCH_MAX_PLAYERS - 1) {
        work = DWC_MATCH;
        work->profileIds[DWC_MATCH->peerCount + 1] = 0;
    }
    DWC_MATCH->resend.command = 0xff;
    if (DWC_MATCH->nat.cookie != 0) {
        GsNat_CancelNegotiation(DWC_MATCH->nat.cookie);
        DWC_MATCH->nat.cookie = 0;
    }
    work = DWC_MATCH;
    work->memberCount = DWC_MATCH->peerCount;
    DWC_MATCH->requestProfileId = 0;
    if (isHostSide == 0) {
        if (DWC_MATCH->matchType != DWC_MATCH_JOIN) DwcMatch_RestartPeerMatch();
    } else if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY) {
        DwcMatch_SetState(DWC_STATE_SEARCH);
        DWC_MATCH->queryWait = 2;
        work = DWC_MATCH;
        work->queryWaitTick = OS_GetTick();
    } else if (DWC_MATCH->matchType == DWC_MATCH_FRIENDS) {
        DwcMatch_SetState(DWC_STATE_RESERVE);
        DwcMatch_RequestNextFriendMatch(1, 0, 0);
    } else if (DWC_MATCH->matchType == DWC_MATCH_HOST) {
        DwcMatch_SetState(DWC_STATE_DROP_PEERS);
        DWC_MATCH->dropMask = 0;
        DWC_MATCH->dropWait = 0;
        DwcMatch_ClosePlayerConnection(profileId);
        for (i = 1; i <= DWC_MATCH->peerCount; i++) {
            if (DwcMatch_SendTimedPeerCommand(DWC_MATCH->profileIds[i], DWC_CMD_DROP_PEER) == 0) {
                return 0;
            }
        }
        if (DWC_MATCH->peerCount == 0) DwcMatch_CancelOrRestartMatch(2);
    }
    return 1;
}

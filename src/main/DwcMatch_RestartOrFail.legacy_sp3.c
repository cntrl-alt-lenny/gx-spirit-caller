#include "game/datagrams.h"
#include "game/dwc_match.h"
#include "game/dwc_errors.h"

/* Gives up on the host: a join fails, a search looks for another one. The callers give a profile
 * id, which is not used. Returns 0 when the matching has failed. */
int DwcMatch_RestartOrFail(int unused) {
    int result = 1;
    DwcMatchWork *work;

    if (DWC_MATCH->matchType == DWC_MATCH_JOIN) {
        if (DWC_MATCH->peerCount != 0) {
            DwcMatch_CloseAllPeers();
        }
        DwcMatch_Fail(DWC_ERROR_NETWORK, DWC_DETAIL_HOST_LOST);
        return 0;
    }

    work = DWC_MATCH;
    work->memberCount = DWC_MATCH->peerCount;
    DWC_MATCH->moveProfileId = 0;
    if (DWC_MATCH->nat.cookie != 0) {
        GsNat_CancelNegotiation(DWC_MATCH->nat.cookie);
        DWC_MATCH->nat.cookie = 0;
    }
    if (DWC_MATCH->peerCount != 0) {
        DwcMatch_RestartPeerMatch();
    } else {
        DwcMatch_SetState(DWC_STATE_RESERVE);
        result = DwcMatch_RetrySearch(0);
    }
    return result;
}

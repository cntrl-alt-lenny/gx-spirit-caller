#include "game/datagrams.h"
#include "game/dwc_match.h"

struct Gt2Socket;

/* Cancels the matching at the player's request. A join only closes its connections or, if it has
 * none, withdraws its reservation. The other types undo what the state calls for: reservations, the
 * NAT negotiation, connections. */
void DwcMatch_CancelMatch(void) {
    DWC_MATCH->subjectProfileId = 0;
    if (DWC_MATCH->state == DWC_STATE_WAIT_LISTED) {
        DwcMatch_FinishCancellation();
        return;
    }
    DWC_MATCH->isCancelling = 1;
    if (DWC_MATCH->matchType == DWC_MATCH_JOIN) {
        DWC_MATCH->isCancelling = 1;
        if (DWC_MATCH->peerCount != 0) {
            Gt2_CloseAllConnections(*DWC_MATCH->socket);
        } else {
            if (DwcMatch_CheckCommandResult(DwcMatch_CancelPeerRequest(DWC_MATCH->profileIds[0])) != 0) {
                return;
            }
        }
        DwcMatch_FinishCancellation();
        return;
    }
    if (DWC_MATCH->state == DWC_STATE_RESERVE || DWC_MATCH->state == DWC_STATE_QUERY_PEER ||
        DWC_MATCH->state == DWC_STATE_NAT || DWC_MATCH->state == DWC_STATE_CONNECT ||
        DWC_MATCH->state == DWC_STATE_ACCEPT_NAT ||
        DWC_MATCH->state == DWC_STATE_ACCEPT_CONNECT) {
        if (DWC_MATCH->requestProfileId != 0) {
            if (DwcMatch_CheckCommandResult(DwcMatch_CancelPeerRequest(DWC_MATCH->profileIds[0])) != 0) {
                return;
            }
        }
        if (DwcMatch_CheckCommandResult(DwcMatch_CancelPendingPlayer()) != 0) {
            return;
        }
    }
    if (DWC_MATCH->nat.cookie != 0) {
        GsNat_CancelNegotiation(DWC_MATCH->nat.cookie);
        DWC_MATCH->nat.cookie = 0;
    }
    if (DWC_MATCH->peerCount != 0) {
        DWC_MATCH->isCancelling = 1;
        Gt2_CloseAllConnections(*DWC_MATCH->socket);
    }
    DwcMatch_FinishCancellation();
}

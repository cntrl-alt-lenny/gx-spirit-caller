#include "../game/dwc_match.h"

/* Withdraws the reservation sent to `profileId`. Returns the result of the send. */
int DwcMatch_CancelPeerRequest(int profileId) {
    int result = DwcMatch_SendMatchCommand(DWC_CMD_RESERVE_CANCEL, profileId,
                                           DWC_MATCH->peerAddresses[0], DWC_MATCH->peerPorts[0],
                                           0, 0);

    DWC_MATCH->requestProfileId = 0;

    return result;
}

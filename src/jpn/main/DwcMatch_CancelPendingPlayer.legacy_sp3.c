#include "../game/dwc_match.h"

/* Sends DWC_CMD_ABORT to the console that reserved a place here and frees the reservation. */
int DwcMatch_CancelPendingPlayer(void) {
    int result = 0;
    int value = 0;

    if (DWC_MATCH->isReserved != 0 && DWC_MATCH->reservedProfileId != 0 &&
        DWC_MATCH->reservedProfileId != DWC_MATCH->ownProfileId) {
        result = DwcMatch_SendMatchCommand(DWC_CMD_ABORT, DWC_MATCH->reservedProfileId,
                                           DWC_MATCH->peerAddresses[DWC_MATCH->peerCount + 1],
                                           DWC_MATCH->peerPorts[DWC_MATCH->peerCount + 1],
                                           &value, 1);
        DWC_MATCH->isReserved = 0;
        DWC_MATCH->reservedProfileId = 0;
    }
    return result;
}

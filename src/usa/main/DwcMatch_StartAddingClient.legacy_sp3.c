#include "../game/dwc_match.h"

extern void GsReport_ReportStateChange(struct GsReport *report);

/* Keeps the next place in the match for a player, notes the player behind the members, and tells
 * every member about the new one. Returns 0, or the error of a command. */
int DwcMatch_StartAddingClient(int profileId, int address, int port) {
    int values[2];
    int i;
    int result;

    if (DWC_MATCH->isReserved != 0 && profileId == DWC_MATCH->reservedProfileId) {
        return 0;
    }
    DWC_MATCH->isReserved = 1;
    DWC_MATCH->reservedProfileId = profileId;
    DWC_MATCH->reserveDeferred = 0;
    DWC_MATCH->replyTimeout = 0;
    GsReport_ReportStateChange(DWC_MATCH->report);
    DWC_MATCH->requestProfileId = 0;
    DWC_MATCH->profileIds[DWC_MATCH->memberCount + 1] = profileId;
    DWC_MATCH->peerAddresses[DWC_MATCH->memberCount + 1] = address;
    DWC_MATCH->peerPorts[DWC_MATCH->memberCount + 1] = port;
    DWC_MATCH->queryAddress = address;
    DWC_MATCH->queryPort = port;
    DWC_MATCH->playerIds[DWC_MATCH->memberCount + 1] = DwcMatch_FindFreePlayerId();
    values[0] = profileId;
    values[1] = DWC_MATCH->playerIds[DWC_MATCH->memberCount + 1];
    for (i = 1; i <= DWC_MATCH->memberCount; i++) {
        result = DwcMatch_SendMatchCommand(DWC_CMD_NEW_PEER, DWC_MATCH->profileIds[i],
                                           DWC_MATCH->peerAddresses[i], DWC_MATCH->peerPorts[i],
                                           values, 2);
        if (result != 0) {
            return result;
        }
    }
    DwcMatch_ResetActiveTimer(1);
    return 0;
}

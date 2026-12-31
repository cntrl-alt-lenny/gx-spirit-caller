#include "../game/dwc_match.h"

extern int Dwc_ClosePlayerConnection(int playerId);

/* Keeps the peers whose player ids are in `mask`: tells them to disconnect from the others, and
 * does the same here. */
int DwcMatch_DropUnselectedPeers(int mask) {
    int others[DWC_MATCH_MAX_PLAYERS];
    int selected[DWC_MATCH_MAX_PLAYERS];
    int otherCount = 0;
    int selectedCount = 0;
    int i;

    for (i = 1; i <= DWC_MATCH->peerCount; i++) {
        if (mask & (1 << DWC_MATCH->playerIds[i])) {
            selected[selectedCount] = DWC_MATCH->profileIds[i];
            selectedCount++;
        } else {
            others[otherCount] = DWC_MATCH->profileIds[i];
            otherCount++;
        }
    }
    for (i = 0; i < selectedCount; i++) {
        if (DwcMatch_CheckCommandResult(DwcMatch_SendMatchCommand(
                DWC_CMD_CLOSE_PEERS, selected[i], 0, 0, others, otherCount)) != 0) {
            return 0;
        }
    }
    DWC_MATCH->closeState = 2;
    for (i = 0; i < otherCount; i++) {
        int playerId = DwcMatch_FindPlayerId(others[i], 0);
        if (playerId != 0xff) {
            Dwc_ClosePlayerConnection(playerId);
        }
    }
    DWC_MATCH->closeState = 0;
    return 1;
}

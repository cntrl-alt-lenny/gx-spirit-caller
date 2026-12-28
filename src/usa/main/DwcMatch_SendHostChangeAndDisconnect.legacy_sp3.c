#include "../game/dwc_match.h"

struct Gt2Socket;
extern void Gt2_CloseAllConnections(struct Gt2Socket *socket);

/* Sends the peers the list in `move`, then disconnects them. Returns 0, or the result of the
 * command that failed. */
int DwcMatch_SendHostChangeAndDisconnect(void) {
    int i;

    for (i = 1; i <= DWC_MATCH->peerCount; i++) {
        int result = DwcMatch_SendMatchCommand(DWC_CMD_MOVE, DWC_MATCH->profileIds[i],
                                               DWC_MATCH->peerAddresses[i],
                                               DWC_MATCH->peerPorts[i],
                                               (const int *)&DWC_MATCH->move,
                                               DWC_MATCH->move.count + 1);
        if (result != 0) {
            return result;
        }
    }

    DWC_MATCH->isReserved = 0;
    DWC_MATCH->reservedProfileId = 0;
    DWC_MATCH->closeState = 1;
    Gt2_CloseAllConnections(*DWC_MATCH->socket);
    DWC_MATCH->closeState = 0;
    return 0;
}

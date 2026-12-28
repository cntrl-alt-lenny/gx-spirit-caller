#include "game/dwc_match.h"

struct Gt2Socket;
extern void Gt2_CloseAllConnections(struct Gt2Socket *socket);

/* closeState is 2 meanwhile: DwcMatch_HandleDisconnectDuringMatch then does not start a recovery. */
void DwcMatch_CloseAllPeers(void) {
    DWC_MATCH->closeState = 2;
    Gt2_CloseAllConnections(*DWC_MATCH->socket);
    DWC_MATCH->closeState = 0;
}

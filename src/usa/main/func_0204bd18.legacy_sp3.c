#include "../game/datagrams.h"
#include "../game/dwc_match.h"

struct Gt2Socket;

/* closeState is 2 meanwhile: */
void DwcMatch_CloseAllPeers(void) {
    DWC_MATCH->closeState = 2;
    Gt2_CloseAllConnections(*DWC_MATCH->socket);
    DWC_MATCH->closeState = 0;
}

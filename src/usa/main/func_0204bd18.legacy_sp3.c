#include "../game/datagrams.h"
#include "../game/dwc_match.h"

struct Gt2Socket;

void DwcMatch_CloseAllPeers(void) {
    DWC_MATCH->closeState = 2;
    Gt2_CloseAllConnections(*DWC_MATCH->socket);
    DWC_MATCH->closeState = 0;
}

#include "game/dwc_match.h"
#include "game/dwc_peers.h"

/* How many players are connected, 0 outside of a match. */
int DwcMatch_GetPeerCount(void){
    if (!DwcMatch_GetWork()) {
        return 0;
    }
    return DWC_MATCH->peerCount;
}

#include "game/dwc_match.h"
#include "game/dwc_peers.h"

/* How many connected players are in playerMask, 0 outside of a match. */
int DwcMatch_GetMaskedPeerCount(void){
    if (!DwcMatch_GetWork()) {
        return 0;
    }
    return DWC_MATCH->maskedPeerCount;
}

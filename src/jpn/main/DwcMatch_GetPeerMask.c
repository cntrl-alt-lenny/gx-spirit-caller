#include "../game/dwc_match.h"

/* One bit per player id of the peers: from playerMask, without player 0, or made from the list of
 * the connected peers. */
int DwcMatch_GetPeerMask(int fromPlayerMask) {
    int i;
    int mask = 0;

    if (fromPlayerMask != 0) {
        return DWC_MATCH->playerMask & ~1;
    }
    for (i = 1; i <= DWC_MATCH->peerCount; i++) {
        mask |= 1 << DWC_MATCH->playerIds[i];
    }
    return mask;
}

#include "game/dwc_peers.h"
#include "game/dwc_match.h"

/* Counts the players in playerMask, without one for this console, into maskedPeerCount. */
void DwcMatch_RecountPeers(void) {
    int count = -1;
    int i;

    for (i = 0; i < DWC_MATCH_MAX_PLAYERS; i++) {
        if ((1 << i) & DWC_MATCH->playerMask) {
            count++;
        }
    }
    if (count == -1) {
        DWC_MATCH->maskedPeerCount = 0;
    } else {
        DWC_MATCH->maskedPeerCount = count;
    }
}

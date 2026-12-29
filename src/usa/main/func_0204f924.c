#include "../game/dwc_peers.h"
#include "../game/dwc_match.h"

/* Gives the player ids of the match, and returns how many there are, with this console. */
int DwcMatch_GetPlayerList(unsigned char **playerIds) {
    if (!DwcMatch_GetWork()) {
        return 0;
    }
    *playerIds = DWC_MATCH->playerIds;
    return DWC_MATCH->peerCount + 1;
}

#include "../game/dwc_match.h"

/* Gives the player ids of the match, and returns how many there are, with this console. The caller
 * passes the address of its pointer as an int *. */
int DwcMatch_GetPlayerList(int *playerIds) {
    if (!DwcMatch_GetWork()) {
        return 0;
    }
    *playerIds = (int)DWC_MATCH->playerIds;
    return DWC_MATCH->peerCount + 1;
}

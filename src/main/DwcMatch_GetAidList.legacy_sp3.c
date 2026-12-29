#include "game/dwc_peers.h"
#include <nitro/mi.h>

#include "game/dwc_match.h"

extern unsigned char gDwcMatchAidList[DWC_MATCH_MAX_PLAYERS]; /* the list given out here */

/* Gives the player ids up to the first one that is not in playerMask, and returns how many players
 * the mask holds. */
int DwcMatch_GetAidList(unsigned char **playerIds) {
    int i;

    if (!DwcMatch_GetWork()) {
        return 0;
    }
    MI_CpuFill8(gDwcMatchAidList, 0, sizeof(gDwcMatchAidList));
    for (i = 0; i <= DWC_MATCH->maskedPeerCount; i++) {
        if (!(DWC_MATCH->playerMask & (1 << DWC_MATCH->playerIds[i]))) {
            break;
        }
        gDwcMatchAidList[i] = DWC_MATCH->playerIds[i];
    }
    *playerIds = gDwcMatchAidList;
    return DWC_MATCH->maskedPeerCount + 1;
}

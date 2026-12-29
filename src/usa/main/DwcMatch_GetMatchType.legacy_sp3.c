/* Return -1 while the match work area is unavailable. */

#include "../game/dwc_peers.h"
#include "../game/dwc_match.h"

int DwcMatch_GetMatchType(void) {
    if (DwcMatch_GetWork() == 0) {
        return -1;
    }
    return DWC_MATCH->matchType;
}

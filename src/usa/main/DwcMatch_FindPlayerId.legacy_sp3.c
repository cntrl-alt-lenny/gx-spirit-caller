#include "../game/dwc_match.h"

/* The player id that belongs to a profile id, or 0xff. Index 0 is looked at only on request. */
int DwcMatch_FindPlayerId(int profileId, int includeIndexZero) {
    int i;

    for (i = (includeIndexZero == 0) ? 1 : 0; i <= DWC_MATCH->peerCount; i++) {
        if (profileId == DWC_MATCH->profileIds[i]) {
            return DWC_MATCH->playerIds[i];
        }
    }
    return 0xff;
}

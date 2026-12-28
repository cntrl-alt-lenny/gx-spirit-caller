#include "game/dwc_match.h"

/* With unk1a6 set, skip checks during reservation and check only the host while waiting. */
int DwcMatch_PassesFriendFilter(int *profileIds, unsigned int count) {
    unsigned int i;

    if (DWC_MATCH->unk1a6 != 0) {
        if (DWC_MATCH->state == DWC_STATE_RESERVE) {
            return 1;
        }
    }
    for (i = 0; i < count; i++) {
        if (DwcMatch_HasListedFriend(profileIds[i]) == 0) {
            return 0;
        }
        if (DWC_MATCH->unk1a6 != 0) {
            if (DWC_MATCH->state == DWC_STATE_WAIT_HOST) {
                return 1;
            }
        }
    }
    return 1;
}

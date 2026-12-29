#include "game/dwc_match.h"

/* With relaxFriendChecks set, skip all checks while reserving and check only the host
 * while waiting for the host. */
int DwcMatch_PassesFriendFilter(int *profileIds, unsigned int count) {
    unsigned int i;

    if (DWC_MATCH->relaxFriendChecks != 0) {
        if (DWC_MATCH->state == DWC_STATE_RESERVE) {
            return 1;
        }
    }
    for (i = 0; i < count; i++) {
        if (DwcMatch_HasListedFriend(profileIds[i]) == 0) {
            return 0;
        }
        if (DWC_MATCH->relaxFriendChecks != 0) {
            if (DWC_MATCH->state == DWC_STATE_WAIT_HOST) {
                return 1;
            }
        }
    }
    return 1;
}

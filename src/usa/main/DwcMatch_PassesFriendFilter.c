#include "../game/dwc_match.h"

/* 1 if every one of `profileIds` is a listed friend. With relaxFriendChecks set, DWC_STATE_RESERVE gives 1
 * without a test and DWC_STATE_WAIT_HOST tests only the first one. */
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

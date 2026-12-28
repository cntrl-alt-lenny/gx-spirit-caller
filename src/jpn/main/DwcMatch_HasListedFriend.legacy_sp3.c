#include "../game/dwc_match.h"

extern int DwcFriends_GetFriendProfileId(int index);

int DwcMatch_HasListedFriend(int profileId) {
    int i;

    if (DWC_MATCH->friendList == 0) {
        return 0;
    }

    for (i = 0; i < DWC_MATCH->listedFriendCount; i++) {
        int listed = DwcFriends_GetFriendProfileId(DWC_MATCH->listedFriends[i]);
        if (listed > 0 && listed == profileId) {
            return 1;
        }
    }
    return 0;
}

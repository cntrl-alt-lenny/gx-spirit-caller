#include "../game/dwc_friends.h"
#include "../game/dwc_match.h"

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

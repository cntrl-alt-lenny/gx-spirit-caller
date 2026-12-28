/* DwcFriends_RemoveDuplicate: if a record before friendIndex has this profile ID, the player is saved twice:
 * remove one of the two records, best the one that is not accepted yet. Return 1 if so. */
#include "../game/dwc_session.h"
#include <nitro/dwc_friend.h>

extern int DwcFriends_GetFriendProfileId(int friendIndex);
extern void DwcFriends_DeleteEntry(DwcRecord *friends, int removedIndex, int sameAsIndex);

int DwcFriends_RemoveDuplicate(DwcRecord *friends, int friendIndex, int profileId) {
    int i;

    for (i = 0; i < friendIndex; i++) {
        int otherId = DwcFriends_GetFriendProfileId(i);

        if (otherId != 0 && otherId == profileId) {
            if (DWC_IsBuddyFriendData(&friends[friendIndex])
                && !DWC_IsBuddyFriendData(&friends[i])) {
                DwcFriends_DeleteEntry(friends, i, friendIndex);
            } else {
                DwcFriends_DeleteEntry(friends, friendIndex, i);
            }
            gDwcFriends->isChanged = 1;
            return 1;
        }
    }
    return 0;
}

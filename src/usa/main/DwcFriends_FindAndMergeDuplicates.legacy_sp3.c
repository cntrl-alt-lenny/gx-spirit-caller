#include "../game/dwc_friends.h"
#include <nitro/dwc_friend.h>
#include "../game/dwc_session.h"

/* The original reads the return from this forwarding thunk. */
extern int Dwc_GetFriendDataType(const void *friendData);
int DwcFriends_FindAndMergeDuplicates(DwcRecord *friends, int friendCount, int profileId) {
    int result = -1;
    int value, i, j;
    for (i = 0; i < friendCount; i++) {
        value = DwcFriends_GetFriendProfileId(i);
        if (value != 0) {
            if (value == profileId) {
                result = i;
            }
            for (j = i + 1; j < friendCount; j++) {
                if (value == DwcFriends_GetFriendProfileId(j)) {
                    if (Dwc_GetFriendDataType((void *)((int)friends + i * 12)) == 2 &&
                        Dwc_GetFriendDataType(&friends[j]) == 3) {
                        DWC_SetGsProfileId(&friends[i], value);
                    }
                    if (DWC_IsBuddyFriendData(&friends[j]) != 0) {
                        DWCi_SetBuddyFriendData(&friends[i]);
                    }
                    DwcFriends_DeleteEntry(friends, j, i);
                    gDwcFriends->isChanged = 1;
                }
            }
        }
    }
    return result;
}

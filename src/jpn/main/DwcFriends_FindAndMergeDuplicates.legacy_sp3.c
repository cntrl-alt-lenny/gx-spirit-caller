#include "../game/dwc_session.h"

extern void DwcFriends_DeleteEntry(DwcRecord *friends, int index, int arg);
extern int DwcFriends_GetFriendProfileId(int index);
extern void DWC_SetGsProfileId(void *self, int profileId);
extern void DWCi_SetBuddyFriendData(void *friendData);
/* The original reads the return from this forwarding thunk. */
extern int Dwc_GetFriendDataType(void *friendData);
extern int DWC_IsBuddyFriendData(const void *friendData);
int DwcFriends_FindAndMergeDuplicates(DwcRecord *friends, int friendCount, int profileId) {
    int result = -1;
    int value, i, j;
    for (i = 0; i < friendCount; i++) {
        value = DwcFriends_GetFriendProfileId(i);
        if (value != 0) {
            if (value == profileId) result = i;
            for (j = i + 1; j < friendCount; j++) {
                if (value == DwcFriends_GetFriendProfileId(j)) {
                    if (Dwc_GetFriendDataType((void *)((int)friends + i * 12)) == 2 && Dwc_GetFriendDataType(&friends[j]) == 3)
                        DWC_SetGsProfileId(&friends[i], value);
                    if (DWC_IsBuddyFriendData(&friends[j]) != 0)
                        DWCi_SetBuddyFriendData(&friends[i]);
                    DwcFriends_DeleteEntry(friends, j, i);
                    gDwcFriends->isChanged = 1;
                }
            }
        }
    }
    return result;
}

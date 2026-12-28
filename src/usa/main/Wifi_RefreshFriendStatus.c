#include <nitro/dwc_friend.h>
#include "../game/wifi_session.h"

/* Looks at one friend: brings its entry up to date, or adds one if its state is in the mask. */
void Wifi_RefreshFriendStatus(FriendWatch *watch, DwcRecord *friends, int friendCount, int friendIndex,
                   int stateMask) {
    DwcRecord *friendRecord = &friends[friendIndex];

    if (DWC_IsValidFriendData(friendRecord) == 0) {
        return;
    }

    {
        int entry = Wifi_FindEntryIndexByByteKey(watch, friendIndex);
        if (entry >= 0) {
            FriendStatus *status = &watch->status[entry];
            FriendDetails *details = watch->details;
            FriendDetails *item;
            if (details != 0) {
                item = &details[entry];
            } else {
                item = 0;
            }
            Wifi_ReadFriendStatus(watch, status, item, friendRecord, -1);
            return;
        }
    }

    {
        signed char count = watch->count;
        if (count >= friendCount) {
            return;
        }

        {
            FriendDetails *details;
            FriendStatus *status;
            FriendDetails *item;

            watch->status[count].friendIndex = (char)friendIndex;

            status = &watch->status[count];
            details = watch->details;
            if (details != 0) {
                item = &details[count];
            } else {
                item = 0;
            }

            if (Wifi_ReadFriendStatus(watch, status, item, friendRecord, stateMask) != 0) {
                watch->count = (signed char)(count + 1);
            }
        }
    }
}

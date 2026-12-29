#include "../game/dwc_friends.h"
#include "../game/dwc_session.h"

void DwcFriends_NotifyFriendChange(int index) {
    GpBuddyStatus local; /* Only location is filled and passed to the callback. */

    if (gDwcFriends->buddyCallback != 0 && gDwcFriends->state != DWC_FRIENDS_UPDATING) {
        gDwcFriends->buddyCallback(index, gDwcFriends->buddyArg);
    }
    if (gDwcFriends->statusCallback != 0) {
        int status = DwcFriends_GetFriendStatusAndLocation(&gDwcFriends->friends[index],
                                                           local.location);
        gDwcFriends->statusCallback(index, status, local.location, gDwcFriends->statusArg);
    }
}

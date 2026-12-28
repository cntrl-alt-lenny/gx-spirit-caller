#include "../game/dwc_session.h"

void DwcFriends_NotifyFriendChange(int index) {
    struct {
        char unk000[0x108];
        char location[0x108];
    } local;

    if (gDwcFriends->buddyCallback != 0 && gDwcFriends->state != DWC_FRIENDS_UPDATING) {
        gDwcFriends->buddyCallback(index, gDwcFriends->buddyArg);
    }
    if (gDwcFriends->statusCallback != 0) {
        int status = DwcFriends_GetFriendStatusAndLocation(&gDwcFriends->friends[index],
                                                           local.location);
        gDwcFriends->statusCallback(index, status, local.location, gDwcFriends->statusArg);
    }
}

#include "../game/dwc_friends.h"
#include "../game/dwc_session.h"

int DwcFriends_FindFriendIndex(int key) {
    int i;
    if (gDwcFriends == 0 || key == 0) {
        return -1;
    }
    for (i = 0; i < gDwcFriends->friendCount; i++) {
        if (key == DwcFriends_GetFriendProfileId(i)) {
            return i;
        }
    }
    return -1;
}

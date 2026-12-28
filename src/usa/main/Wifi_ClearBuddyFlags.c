#include <nitro/dwc_friend.h>

#include "../game/wifi_session.h"

extern void Dwc_ClearBuddyFlag(void *friendData);

void Wifi_ClearBuddyFlags(WifiSession *session) {
    int i;

    for (i = 0; i < session->friendCount; i++) {
        if (DWC_IsValidFriendData(&session->player.friends[i]) == 1) {
            Dwc_ClearBuddyFlag(&session->player.friends[i]);
        }
    }
}

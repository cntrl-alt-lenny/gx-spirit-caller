#include <nitro/dwc_friend.h>

#include "../game/wifi_session.h"

/* The number of friend records in use. */
int Wifi_CountFriends(WifiSession *session) {
    int i;
    int count = 0;

    for (i = 0; i < session->friendCount; i++) {
        if (DWC_IsValidFriendData(&session->player.friends[i])) {
            count++;
        }
    }
    return count;
}

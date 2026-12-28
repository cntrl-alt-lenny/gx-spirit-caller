#include "../game/wifi_session.h"

/* Looks up a friend; the lookup itself can write details->data. If the DWC_PRESENCE_ value is
 * in the mask, fills in the status and details->size and returns 1. `details` may be null. */
int Wifi_ReadFriendStatus(FriendWatch *watch, FriendStatus *status, FriendDetails *details,
    DwcRecord *friendRecord, int stateMask) {
    int size;
    unsigned char maxPlayers, playerCount;
    int state;
    char *data;

    if (details != 0) {
        data = details->data;
    } else {
        data = 0;
    }
    size = 0;
    if (watch->mode == FRIEND_WATCH_TEXT) {
        state = DwcFriends_GetFriendStatus(friendRecord, (char *)&maxPlayers,
            (char *)&playerCount, data);
    } else {
        state = DwcFriends_GetStatusWithData(friendRecord, (char *)&maxPlayers,
            (char *)&playerCount, data, &size);
    }
    if ((1 << state) & stateMask) {
        status->state = state;
        status->maxPlayers = maxPlayers;
        status->playerCount = playerCount;
        if (details != 0) {
            details->size = size;
        }
        return 1;
    }
    return 0;
}

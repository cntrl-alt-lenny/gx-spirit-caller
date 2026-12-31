#include "../game/wifi_session.h"

/* The library gets this as DwcFriendsWork.secondFriendCallback, with the session as the last
 * argument. */
void Wifi_ForwardSecondFriendCallback(int a, int b, int c, int d, void *session) {
    int (*callback)(int, int, int, int) = ((WifiSession *)session)->secondFriendCallback;

    if (callback != 0) {
        callback(a, b, c, d);
    }
}

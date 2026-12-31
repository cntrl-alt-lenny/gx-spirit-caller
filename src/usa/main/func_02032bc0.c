#include "../game/wifi_session.h"

/* Given to the friend library with Wifi_ForwardSecondFriendCallback: hands its first two values on to the game's
 * callback, if one is set.
 * It is kept as DwcFriendsWork.firstFriendCallback. */
void Wifi_ForwardFirstFriendCallback(int a, int b, void *session, int unused) {
    void (*callback)(int, int) = ((WifiSession *)session)->firstFriendCallback;

    if (callback != 0) {
        callback(a, b);
    }
}

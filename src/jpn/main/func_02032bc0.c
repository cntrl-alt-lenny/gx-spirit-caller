#include "../game/wifi_session.h"

/* Given to the friend library with Wifi_ForwardSecondFriendCallback: hands its first two values on to the game's
 * callback at 0xef4, if one is set.
 * It is kept as DwcFriendsWork.unk54. */
void Wifi_ForwardFirstFriendCallback(int a, int b, void *session, int unused) {
    void (*callback)(int, int) = ((WifiSession *)session)->unkEf4;

    if (callback != 0) {
        callback(a, b);
    }
}

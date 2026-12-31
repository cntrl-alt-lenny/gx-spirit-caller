#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/* Forward the two values from the friend library if the session has a callback. */
void Wifi_ForwardFirstFriendCallback(int a, int b, void *session, int unused) {
    void (*callback)(int, int) = ((WifiSession *)session)->firstFriendCallback;

    if (callback != 0) {
        callback(a, b);
    }
}

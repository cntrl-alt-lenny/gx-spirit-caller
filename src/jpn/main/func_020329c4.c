#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/* The last argument is the session. */
void Wifi_ForwardSecondFriendCallback(int a, int b, int c, int d, void *session) {
    int (*callback)(int, int, int, int) = ((WifiSession *)session)->secondFriendCallback;

    if (callback != 0) {
        callback(a, b, c, d);
    }
}

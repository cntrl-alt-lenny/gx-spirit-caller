#include "game/wifi_link.h"
#include "game/wifi_session.h"

/* The library's callback for a friend's status (DwcStatusCallback): passes it on to the game.
 * `arg` is the session. */
void Wifi_OnFriendStatus(int friendIndex, int status, char *location, int arg) {
    WifiSession *session = (WifiSession *)arg;
    WifiFriendStatusCallback callback = session->friendStatusCallback;

    if (callback != 0) {
        callback(friendIndex, status, location);
    }
}

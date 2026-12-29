#include "game/wifi_link.h"
#include "game/wifi_session.h"

/* The library's callback for the end of the friend update (DwcUpdateCallback); `arg` is the
 * session. */
void Wifi_OnFriendSyncDone(int error, int isChanged, int arg) {
    WifiSession *session = (WifiSession *)arg;

    session->flags &= ~SESSION_UPDATES_FRIENDS;
    if (Wifi_CaptureError(session) != 0) {
        return;
    }
    if (isChanged != 0) {
        session->flags |= SESSION_FRIENDS_CHANGED;
    }
    if (session->friendUpdateCallback != 0) {
        session->friendUpdateCallback(isChanged);
    }
}

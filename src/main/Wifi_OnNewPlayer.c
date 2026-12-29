#include "game/wifi_link.h"
#include "game/wifi_session.h"

/* The library's callback for a new player (DwcNewPeerCallback): passes it on. `arg` is the
 * session. */
void Wifi_OnNewPlayer(int friendIndex, void *arg) {
    WifiSession *session = arg;
    WifiNewPlayerCallback callback = session->newPlayerCallback;

    if (callback != 0) {
        callback(friendIndex);
    }
}

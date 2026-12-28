#include "../game/wifi_session.h"

/* The library calls this when the host's match is closed to new players: passes it on. */
void Wifi_OnMatchClosedToNewPlayers(void *arg) {
    WifiSession *session = arg;
    void (*callback)(void) = session->matchClosedCallback;

    if (callback != 0) {
        callback();
    }
}

#include "../game/wifi_session.h"

/* The library calls this when the host's match is closed to new players: passes it on. */
void func_02032bd8(WifiSession *session) {
    void (*callback)(void) = session->matchClosedCallback;

    if (callback != 0) {
        callback();
    }
}

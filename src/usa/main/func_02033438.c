#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/* Returns -1 if no login was started, else 0. */
int Wifi_LogOut(WifiSession *session) {
    if (!(session->flags & SESSION_UPDATE_ENABLED)) {
        return -1;
    }
    session->flags &= ~SESSION_UPDATE_ENABLED;
    Wifi_ResetMatch(session);
    Dwc_ShutDownSession();
    return 0;
}

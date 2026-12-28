#include "../game/wifi_session.h"

extern int Wifi_ResetMatch(WifiSession *session);
extern void Dwc_ShutDownSession(void);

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

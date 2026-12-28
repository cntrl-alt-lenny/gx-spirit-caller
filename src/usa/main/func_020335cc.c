#include "../game/wifi_session.h"

extern void Dwc_UpdateSession(void);

void Wifi_UpdateSession(WifiSession *session) {
    if ((session->flags & SESSION_UPDATE_ENABLED) == 0) {
        return;
    }
    if (Wifi_CaptureError(session) == 0) {
        Wifi_UpdateKeepAlive(session);
    }
    Dwc_UpdateSession();
    Wifi_CaptureError(session);
}

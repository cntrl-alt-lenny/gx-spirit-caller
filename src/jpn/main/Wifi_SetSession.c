#include "../game/wifi_session.h"

extern WifiSession *gWifiSession;

void Wifi_SetSession(WifiSession *session) {
    gWifiSession = session;
}

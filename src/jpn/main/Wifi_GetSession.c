#include "../game/wifi_session.h"

extern WifiSession *gWifiSession;

WifiSession *Wifi_GetSession(void) {
    return gWifiSession;
}

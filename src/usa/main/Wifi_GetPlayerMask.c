/* The players in the match, one bit for each. The session is not used. */
#include "../game/wifi_session.h"

int Wifi_GetPlayerMask(WifiSession *session) {
    return Dwc_GetPlayerMask();
}

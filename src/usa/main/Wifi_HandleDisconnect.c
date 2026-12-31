#include "../game/wifi_data.h"
#include "../game/wifi_link.h"

struct WifiSession;                 /* game/wifi_session.h */

struct LinkTask;

/* The callback for closed connections; ignores what it is told and ends the match if other players
 * are left. */
void Wifi_HandleDisconnect(int error, int isLocal, int isHost, int playerId, int friendIndex)
{
    if (!Wifi_GetLinkTask()) {
        return;
    }
    if (Dwc_GetPlayerCount() > 1) {
        Wifi_EndMatch(Wifi_GetSession());
    }
    gWifiExchangeStarted = 0;
}

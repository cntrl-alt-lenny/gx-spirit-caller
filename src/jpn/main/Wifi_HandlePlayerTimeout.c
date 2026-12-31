#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/* Wifi_ClosePlayerConnection  closes that player's connection */

/* The library's timeout callback: closes the player's connection and passes it on. */
void Wifi_HandlePlayerTimeout(int playerId) {
    WifiSession *session = Wifi_GetSession();

    Wifi_ClosePlayerConnection((int)session, playerId);
    if (session->timeoutCallback == 0) {
        return;
    }
    session->timeoutCallback(playerId);
}

#include "game/wifi_session.h"

extern int func_020338a8(int unused, int playerId);     /* closes that player's connection */

/* The library's timeout callback: closes the player's connection and passes it on. */
void func_02032cfc(int playerId) {
    WifiSession *session = Wifi_GetSession();

    func_020338a8((int)session, playerId);
    if (session->timeoutCallback == 0) return;
    session->timeoutCallback(playerId);
}

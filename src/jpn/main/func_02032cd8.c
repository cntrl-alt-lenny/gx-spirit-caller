#include "../game/wifi_session.h"

/* The library's send callback: passes it on. */
void func_02032cd8(int size, int playerId) {
    WifiSession *session = Wifi_GetSession();

    if (session->sendCallback == 0) return;
    session->sendCallback(size, playerId);
}

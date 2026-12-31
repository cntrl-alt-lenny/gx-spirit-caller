#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/* The library's send callback: passes it on. */
void Wifi_OnDataSent(int size, int playerId) {
    WifiSession *session = Wifi_GetSession();

    if (session->sendCallback == 0) {
        return;
    }
    session->sendCallback(size, playerId);
}

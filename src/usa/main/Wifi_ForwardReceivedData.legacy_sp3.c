#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/* The library's receive callback: passes it on. */
void Wifi_ForwardReceivedData(int playerId, void *data, int size) {
    WifiSession *session = Wifi_GetSession();

    if (session->receiveCallback == 0) {
        return;
    }
    session->receiveCallback(playerId, data, size);
}

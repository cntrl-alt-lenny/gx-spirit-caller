#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/* The library's ping callback: keeps the latency by player number and passes it on. */
void Wifi_HandlePingResult(int latency, int playerId) {
    WifiSession *session = Wifi_GetSession();

    session->latency[playerId] = latency;
    if (session->pingCallback == 0) {
        return;
    }
    session->pingCallback(latency, playerId);
}

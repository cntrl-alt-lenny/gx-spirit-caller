#include "../game/wifi_session.h"

/* The library's ping callback: keeps the latency by player number and passes it on. */
void func_02032bf0(int latency, int playerId) {
    WifiSession *session = Wifi_GetSession();

    session->latency[playerId] = latency;
    if (session->pingCallback == 0) return;
    session->pingCallback(latency, playerId);
}

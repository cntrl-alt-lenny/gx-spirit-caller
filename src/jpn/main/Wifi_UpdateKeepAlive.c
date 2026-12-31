#include "../game/dwc_status.h"
#include <nitro/os_time.h>
#include "../game/wifi_session.h"

extern unsigned long long _ll_udiv(unsigned long long, unsigned long long);

/* Sends the keep-alive message again once a quarter of the timeout has passed. */
void Wifi_UpdateKeepAlive(WifiSession *session) {
    WifiKeepAlive *keepAlive = &session->keepAlive;
    unsigned long long elapsed;
    int matched = (session->flags & SESSION_MATCH_FOUND) ? 1 : 0;

    if (matched == 0) {
        return;
    }
    if (Dwc_GetPlayerCount() <= 1) {
        return;
    }
    if (session->timeout == 0) {
        return;
    }
    if (keepAlive->size == 0 || keepAlive->data == 0) {
        return;
    }
    elapsed = OS_GetTick() - keepAlive->lastTick;
    elapsed = _ll_udiv(elapsed << 6, 33514) << 2;   /* four times the milliseconds */
    if (elapsed < session->timeout) {
        return;
    }
    Wifi_SendToPlayers(session, Wifi_GetPlayerMask(session), keepAlive->data, keepAlive->size);
    keepAlive->lastTick = OS_GetTick();
}

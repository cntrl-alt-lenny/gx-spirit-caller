#include <nitro/os_time.h>
#include "../game/wifi_session.h"

/* Sets the message to keep the match alive with. Does nothing during a match. */
void Wifi_SetKeepAlive(WifiSession *session, int size, void *data) {
    WifiKeepAlive *keepAlive;
    unsigned long long tick;

    if (Wifi_IsMatchConnected(session) != 0) {
        return;
    }
    keepAlive = &session->keepAlive;
    tick = OS_GetTick();
    /* Two words through two pointers, as the original stores them. */
    ((unsigned int *)&session->keepAlive.lastTick)[0] = (unsigned int)tick;
    ((unsigned int *)&keepAlive->lastTick)[1] = (unsigned int)(tick >> 32);
    keepAlive->size = size;
    keepAlive->data = data;
}

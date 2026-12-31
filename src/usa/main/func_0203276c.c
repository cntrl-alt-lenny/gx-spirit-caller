#include "../game/wifi_session.h"

/* Frees the buffers of the other players. */
void Wifi_FreeSessionBuffer(WifiSession *session) {
    if (session->playerBuffers == 0) {
        return;
    }
    Wifi_FreeBlock(session, session->playerBuffers);
    session->playerBuffers = 0;
}

#include "../game/wifi_session.h"

extern void Wifi_SetUpReceiveBuffers(WifiSession *session);

/* The library's callback for the end of a search for strangers (DwcMatchCallback); `arg` is the
 * session. */
void Wifi_OnSearchDone(int error, int isCancelled, int arg) {
    WifiSession *session = (WifiSession *)arg;

    if (Wifi_CaptureError(session) != 0) {
        return;
    }
    session->flags |= SESSION_MATCH_ENDED;
    if (isCancelled == 0) {
        session->flags |= SESSION_MATCH_FOUND;
        Wifi_SetUpReceiveBuffers(session);
    } else {
        session->flags &= ~SESSION_MATCH_FOUND;
    }
    if (session->matchCallback != 0) {
        session->matchCallback(isCancelled);
    }
}

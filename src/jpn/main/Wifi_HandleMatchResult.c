#include "../game/wifi_session.h"

extern void Wifi_SetUpReceiveBuffers(WifiSession *session);

/* The library's callback for hosting or joining (DwcFriendMatchCallback); `arg` is the session. */
void Wifi_HandleMatchResult(int error, int isCancelled, int isSelf, int isHost, int friendIndex,
                            int arg) {
    WifiSession *session = (WifiSession *)arg;
    int wasSelfCancelled;

    if (Wifi_CaptureError(session) != 0) {
        return;
    }
    if (isCancelled == 0) {
        session->flags |= SESSION_MATCH_ENDED | SESSION_MATCH_FOUND;
        Wifi_SetUpReceiveBuffers(session);
    } else {
        wasSelfCancelled = (session->flags & SESSION_SELF_CANCELLED) ? 1 : 0;
        if (wasSelfCancelled == 0) {
            if (isSelf != 0) {
                session->flags |= SESSION_SELF_CANCELLED;
            } else {
                session->flags &= ~SESSION_SELF_CANCELLED;
            }
        }
        if (isSelf == 0) {
            if (isHost != 0) {
                session->flags = (session->flags | SESSION_MATCH_ENDED) & ~SESSION_MATCH_FOUND;
            }
        } else {
            session->flags = (session->flags | SESSION_MATCH_ENDED) & ~SESSION_MATCH_FOUND;
        }
    }
    if (session->friendMatchCallback != 0) {
        session->friendMatchCallback(isCancelled, isSelf, isHost, friendIndex);
    }
}

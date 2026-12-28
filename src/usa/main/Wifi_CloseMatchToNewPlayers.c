#include "../game/wifi_session.h"

extern int Wifi_CloseHostToNewPlayers(struct WifiSession *arg);          /* asks the library for it; `arg` is the session */

/* Sets or clears SESSION_CLOSE_MATCH. The library is asked to close the match in both cases. */
int Wifi_CloseMatchToNewPlayers(WifiSession *session, int isClosed) {
    session->flags = isClosed ? (session->flags | SESSION_CLOSE_MATCH)
                              : (session->flags & ~SESSION_CLOSE_MATCH);
    return Wifi_CloseHostToNewPlayers(session);
}

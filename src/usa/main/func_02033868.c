#include "../game/wifi_session.h"

extern int Dwc_GetPlayerCount(void);

/* Leaves the match, if there is one, and forgets how matching went. Always returns 0. */
int Wifi_ResetMatch(WifiSession *session) {
    if (Dwc_GetPlayerCount() > 1) {
        Wifi_EndMatch(session);
    }
    session->flags &= ~SESSION_MATCH_FOUND;
    session->flags &= ~SESSION_MATCH_ENDED;
    session->flags &= ~SESSION_SELF_CANCELLED;
    session->flags &= ~SESSION_LEAVING_MATCH;
    session->flags &= ~SESSION_CLOSE_MATCH;
    return 0;
}

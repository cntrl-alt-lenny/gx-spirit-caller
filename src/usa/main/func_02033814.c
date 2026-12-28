#include "../game/wifi_session.h"

extern int Dwc_GetPlayerCount(void);
extern int Dwc_EndMatch(void);

/* Leaves the match. Returns 0 while an earlier call is still at it, else the library's result. */
int Wifi_EndMatch(WifiSession *session) {
    int result;

    if (session->flags & SESSION_LEAVING_MATCH) {
        return 0;
    }
    if (Dwc_GetPlayerCount() > 1) {
        session->flags |= SESSION_LEAVING_MATCH;
    }
    result = Dwc_EndMatch();
    if (result != 0) {
        session->flags &= ~SESSION_LEAVING_MATCH;
    }
    return result;
}

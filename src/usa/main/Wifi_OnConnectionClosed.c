#include "../game/dwc_peers.h"
#include "../game/dwc_status.h"
#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

extern int Wifi_CloseHostToNewPlayers(struct WifiSession *arg);          /* the host takes no new players any more */
extern int DwcMatch_StartReporting(void);

/* The library's callback for a closed connection (DwcClosedCallback); `arg` is the session. When
 * the last other player has gone, the match is over, except for a host that is neither leaving it
 * nor closing it to new players: that one stays in the match. */
void Wifi_OnConnectionClosed(int error, int isLocal, int isHost, int playerId, int friendIndex,
                             int arg) {
    WifiSession *session = (WifiSession *)arg;

    if (Wifi_CaptureError(session) != 0) {
        return;
    }
    if (isLocal == 0 && isHost != 0) {
        Wifi_EndMatch(session);
    }
    if (Dwc_GetPlayerCount() == 1) {
        if (DwcMatch_GetMatchType() != DWC_MATCH_HOST ||
            (session->flags & SESSION_LEAVING_MATCH)) {
            session->flags &= ~SESSION_MATCH_FOUND;
            session->flags &= ~SESSION_MATCH_ENDED;
            session->flags &= ~SESSION_SELF_CANCELLED;
            session->flags &= ~SESSION_LEAVING_MATCH;
            session->flags |= SESSION_MATCH_OVER;
            DwcMatch_StartReporting();
        }
        if (DwcMatch_GetMatchType() == DWC_MATCH_HOST && (session->flags & SESSION_CLOSE_MATCH)) {
            Wifi_EndMatch(session);
            session->flags |= SESSION_MATCH_OVER;
        }
    } else {
        if (DwcMatch_GetMatchType() == DWC_MATCH_HOST && (session->flags & SESSION_CLOSE_MATCH)) {
            Wifi_CloseHostToNewPlayers(session);
        }
    }
    if (session->closedCallback != 0) {
        session->closedCallback(error, isLocal, isHost, playerId, friendIndex);
    }
}

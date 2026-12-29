#include "game/dwc_connections.h"
#include "game/wifi_link.h"
#include "game/wifi_session.h"

/* Wifi_OnNewPlayer  a new player has come */

/* Joins the match a friend hosts. Returns 0 if that cannot start now. */
int Wifi_JoinFriend(WifiSession *session, int friendIndex) {
    session->flags &= ~SESSION_MATCH_FOUND;
    session->flags &= ~SESSION_MATCH_ENDED;
    session->flags &= ~SESSION_SELF_CANCELLED;
    session->flags &= ~SESSION_LEAVING_MATCH;
    session->flags &= ~SESSION_CLOSE_MATCH;
    return Dwc_JoinFriend(friendIndex, Wifi_HandleMatchResult, (int)session, Wifi_OnNewPlayer,
                          session);
}

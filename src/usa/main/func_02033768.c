#include "../game/wifi_session.h"

extern void Wifi_HandleMatchResult(int error, int isCancelled, int isSelf, int isHost,
                                   int friendIndex, int arg);
extern void Wifi_OnNewPlayer(int friendIndex, void *arg);          /* a new player has come */
extern int Dwc_JoinFriend(int friendIndex, DwcFriendMatchCallback callback, int arg,
                          DwcNewPeerCallback newPlayerCallback, void *newPlayerArg);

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

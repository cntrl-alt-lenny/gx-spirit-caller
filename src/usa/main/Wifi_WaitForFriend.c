#include "../game/wifi_session.h"

extern void Wifi_HandleMatchResult(int error, int isCancelled, int isSelf, int isHost,
                                   int friendIndex, int arg);
extern void Wifi_OnNewPlayer(int friendIndex, void *arg);          /* a new player has come */
extern int Dwc_HostFriendMatch(int playerCount, DwcFriendMatchCallback callback, int arg,
                               DwcNewPeerCallback newPlayerCallback, void *newPlayerArg);

/* Hosts a match for friends. Returns 0 if that cannot start now. */
int Wifi_WaitForFriend(WifiSession *session, int playerCount) {
    session->flags &= ~SESSION_MATCH_FOUND;
    session->flags &= ~SESSION_MATCH_ENDED;
    session->flags &= ~SESSION_SELF_CANCELLED;
    session->flags &= ~SESSION_LEAVING_MATCH;
    session->flags &= ~SESSION_CLOSE_MATCH;
    session->flags &= ~SESSION_CLOSE_MATCH;     /* twice in the original too */
    return Dwc_HostFriendMatch(playerCount, Wifi_HandleMatchResult, (int)session, Wifi_OnNewPlayer,
                               session);
}

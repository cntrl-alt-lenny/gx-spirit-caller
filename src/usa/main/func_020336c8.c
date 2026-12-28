#include "../game/wifi_session.h"

extern int Wifi_EvaluateCandidate(int serverIndex, void *arg);
extern void Wifi_OnSearchDone(int error, int isCancelled, int arg);
extern int Dwc_SearchForOpponent(int playerCount, const char *filter, DwcMatchCallback callback,
                                 int arg, DwcEvaluateCallback rateCallback, void *rateArg);

/* Looks for strangers to play with. Returns 0 if that cannot start now. */
int Wifi_SearchForOpponent(WifiSession *session, int playerCount, const char *filter) {
    session->flags &= ~SESSION_MATCH_FOUND;
    session->flags &= ~SESSION_MATCH_ENDED;
    session->flags &= ~SESSION_SELF_CANCELLED;
    session->flags &= ~SESSION_LEAVING_MATCH;
    session->flags &= ~SESSION_CLOSE_MATCH;
    return Dwc_SearchForOpponent(playerCount, filter, Wifi_OnSearchDone, (int)session,
                                 Wifi_EvaluateCandidate, session);
}

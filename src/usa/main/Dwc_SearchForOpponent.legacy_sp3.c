/* Dwc_SearchForOpponent: look for playerCount - 1 other players, whoever they are, that fit the
 * filter. rateCallback gives the game's opinion of each. Return 0 if this console is not logged in
 * or busy. */
#include "../game/dwc_session.h"

extern void Dwc_ClearConnections(void);
extern void DwcMatch_StartOpponentSearch(int maxMembers, const char *filter,
                                         DwcMatchedCallback callback, void *arg,
                                         DwcEvaluateCallback evaluate, void *evaluateArg);
extern void Dwc_HandleMatchResult(int error, int isCancelled, int isSelf, int isHost,
                                  int friendIndex, void *unused);

int Dwc_SearchForOpponent(int playerCount, const char *filter, DwcMatchCallback callback, int arg,
                          DwcEvaluateCallback rateCallback, void *rateArg) {
    DwcSession *session;

    if (Dwc_HasError() != 0 || gDwcControl->state != DWC_SESSION_ONLINE) {
        return 0;
    }
    Dwc_ClearConnections();
    gDwcControl->matchCallback = callback;
    session = gDwcControl;
    session->matchArg = arg;
    Dwc_SetSessionState(DWC_SESSION_MATCHING);
    DwcMatch_StartOpponentSearch((playerCount - 1) & 0xff, filter, Dwc_HandleMatchResult, 0,
                                 rateCallback, rateArg);
    return 1;
}

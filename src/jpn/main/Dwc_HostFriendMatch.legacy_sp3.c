/* Dwc_HostFriendMatch: wait for friends to join a match with playerCount players. Return 0 if this
 * console is not logged in or busy. */
#include "../game/dwc_session.h"

extern void Dwc_ClearConnections(void);
extern void Dwc_HandleMatchResult(int error, int isCancelled, int isSelf, int isHost,
                                  int friendIndex, void *unused);
extern void DwcMatch_StartHosting(int maxMembers, DwcMatchedCallback callback, void *arg,
                                  DwcNewPeerCallback newPeerCallback, void *newPeerArg);

int Dwc_HostFriendMatch(int playerCount, DwcFriendMatchCallback callback, int arg,
                        DwcNewPeerCallback newPlayerCallback, void *newPlayerArg) {
    if (Dwc_HasError() != 0 || gDwcControl->state != DWC_SESSION_ONLINE) {
        return 0;
    }
    Dwc_ClearConnections();
    gDwcControl->friendMatchCallback = callback;
    gDwcControl->friendMatchArg = arg;
    gDwcControl->playerId = 0;
    Dwc_SetSessionState(DWC_SESSION_MATCHING);

    DwcMatch_StartHosting((playerCount - 1) & 0xff, Dwc_HandleMatchResult, 0, newPlayerCallback,
                          newPlayerArg);
    return 1;
}

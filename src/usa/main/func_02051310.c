#include "../game/dwc_match.h"

extern int DwcMatch_CheckGpResult(int result);

/* Waits for up to `maxMembers` friends to join this console, which is player 0. */
void DwcMatch_StartHosting(int maxMembers, DwcMatchedCallback callback, void *arg,
                           DwcNewPeerCallback newPeerCallback, void *newPeerArg) {
    DwcMatch_ConfigureMatch(DWC_MATCH_HOST, maxMembers, callback, arg);
    DWC_MATCH->newPeerCallback = newPeerCallback;
    DWC_MATCH->newPeerArg = newPeerArg;
    DWC_MATCH->profileIds[0] = DWC_MATCH->ownProfileId;
    DWC_MATCH->playerMask = 1;
    DWC_MATCH->maskedPeerCount = 0;
    gDwcMatchOnce.isDone = 0;

    DwcMatch_SetState(DWC_STATE_HOSTING);
    if (DwcMatch_CheckGpResult(DwcMatch_PublishHostCapacity()) != 0) {
        return;
    }
    if (DWC_MATCH->report != 0) {
        return;
    }
    DwcMatch_InitServerReporting(DWC_MATCH->ownProfileId);
}

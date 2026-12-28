#include "../game/dwc_match.h"
#include "../game/server_browser.h"

extern int DwcMatch_CheckBrowserResult(int result);
extern int DwcFriends_SetPresence(int status, char *statusString, char *locationString);
extern int DwcMatch_CheckGpResult(int result);
extern void DwcMatch_HandleBrowserEvent(struct GsBrowser *browser, int event,
                                        struct GsServer *newServer, void *unused);
extern unsigned int gDwcEmptyStatusText[1]; /* a zero word: an empty text */

/* Joins the friend `profileId`, who is hosting. */
void DwcMatch_StartFriendJoin(int profileId, DwcMatchedCallback callback, void *arg,
                              DwcNewPeerCallback newPeerCallback, void *newPeerArg) {
    DwcMatch_ConfigureMatch(DWC_MATCH_JOIN, 0, callback, arg);
    DWC_MATCH->newPeerCallback = newPeerCallback;
    DWC_MATCH->newPeerArg = newPeerArg;
    DWC_MATCH->isReserved = 1;
    DWC_MATCH->reservedProfileId = DWC_MATCH->ownProfileId;
    DWC_MATCH->profileIds[0] = profileId;
    DwcMatch_SetState(DWC_STATE_RESERVE);
    if (DWC_MATCH->browser == 0) {
        DWC_MATCH->browser = GsBrowser_CreateBrowser(
            DWC_MATCH->gameName, DWC_MATCH->gameName, DWC_MATCH->secretKey, 0, 20, 1, 0,
            DwcMatch_HandleBrowserEvent, 0);
    }
    if (DWC_MATCH->browser == 0) {
        if (DwcMatch_CheckBrowserResult(5) != 0) return;
    }
    if (DwcMatch_CheckGpResult(DwcFriends_SetPresence(5, (char *)gDwcEmptyStatusText, 0)) != 0) return;
    if (DWC_MATCH->report == 0) {
        if (DwcMatch_InitServerReporting(DWC_MATCH->ownProfileId) != 0) return;
    }
    if (DwcMatch_CheckCommandResult(DwcMatch_RequestMatch(DWC_MATCH->profileIds[0], 0)) != 0) return;
}

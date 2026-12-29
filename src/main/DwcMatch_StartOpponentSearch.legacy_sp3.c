#include "game/dwc_match.h"
#include "game/server_browser.h"

extern void Dwc_FreeMemory(int allocationKind, void *memory, int size);
extern void *Dwc_AllocateMemory(int allocationKind, int size);
extern int DwcMatch_FormatSearchFilter(char *buffer, int profileId, int players, int type);
extern int Runtime_GetStringLength(const char *text); /* strlen */
extern void MI_CpuCopyBytes(const void *source, void *destination, int size); /* copies bytes */
extern int DwcMatch_CheckBrowserResult(int result);
extern int DwcFriends_SetPresence(int status, char *statusString, char *locationString);
extern void DwcMatch_HandleBrowserEvent(struct GsBrowser *browser, int event,
                                        struct GsServer *newServer, void *unused);
extern char gDwcMatchFilterJoinText[]; /* " and ()" */
extern unsigned int gDwcEmptyStatusText[1]; /* a zero word: an empty text */

/* Looks for strangers to play with: up to `maxMembers` others. `filter`, if not null, narrows
 * the search; `evaluate` rates the servers found. */
void DwcMatch_StartOpponentSearch(int maxMembers, const char *filter,
                                  DwcMatchedCallback callback, void *arg,
                                  DwcEvaluateCallback evaluate, void *evaluateArg) {
    char buffer[0x100];
    char *old = gDwcMatchExtraFilter;
    int size;

    if (old != 0) {
        Dwc_FreeMemory(4, old, 0);
        gDwcMatchExtraFilter = 0;
    }
    if (filter != 0) {
        /* Keep only as much of the filter as fits beside the fixed one. */
        size = DwcMatch_FormatSearchFilter(buffer, -1, DWC_MATCH_MAX_PLAYERS, 3);
        size = sizeof(buffer) - size - Runtime_GetStringLength(gDwcMatchFilterJoinText);
        gDwcMatchExtraFilter = Dwc_AllocateMemory(4, size);
        if (gDwcMatchExtraFilter == 0) {
            DwcMatch_Fail(9, -80001);
            return;
        }
        MI_CpuCopyBytes(filter, gDwcMatchExtraFilter, size);
        (gDwcMatchExtraFilter + size)[-1] = 0;
    }
    DwcMatch_ConfigureMatch(DWC_MATCH_ANYBODY, maxMembers, callback, arg);
    DWC_MATCH->evaluateCallback = evaluate;
    DWC_MATCH->evaluateArg = evaluateArg;
    DwcMatch_SetState(DWC_STATE_WAIT_LISTED);
    if (DWC_MATCH->browser == 0) {
        DWC_MATCH->browser = GsBrowser_CreateBrowser(
            DWC_MATCH->gameName, DWC_MATCH->gameName, DWC_MATCH->secretKey, 0, 20, 1, 0,
            DwcMatch_HandleBrowserEvent, 0);
    }
    if (DWC_MATCH->browser == 0) {
        if (DwcMatch_CheckBrowserResult(5) != 0) return;
    }
    DwcFriends_SetPresence(3, (char *)gDwcEmptyStatusText, 0);
    if (DwcMatch_CheckBrowserResult(DwcMatch_QueryServers(DWC_MATCH->ownProfileId)) != 0) return;
    if (DWC_MATCH->report == 0) {
        DwcMatch_InitServerReporting(DWC_MATCH->ownProfileId);
    }
    DwcMatch_ResetActiveTimer(0);
}

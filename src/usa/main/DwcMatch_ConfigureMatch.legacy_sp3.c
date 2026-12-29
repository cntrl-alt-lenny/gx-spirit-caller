#include "../game/dwc_match.h"

extern void GsReport_RegisterKeyName(int id, int name);
extern char gDwcMatchEvalKeyName[]; /* "dwc_eval" */
extern char gDwcMatchPidKey[]; /* "dwc_pid" */
extern char gDwcMatchTypeKey[]; /* "dwc_mtype" */
extern char gDwcMatchReservationKey[]; /* "dwc_mresv" */
extern char gDwcMatchVersionKey[]; /* "dwc_mver" */

/* Starts a match of the given kind afresh and names the server keys matching uses. */
void DwcMatch_ConfigureMatch(int matchType, int maxMembers, DwcMatchedCallback callback,
                             void *arg) {
    DwcMatch_ResetMatch(0);
    DWC_MATCH->matchType = matchType;
    DWC_MATCH->maxMembers = maxMembers;
    DWC_MATCH->matchedCallback = callback;
    DWC_MATCH->matchedArg = arg;
    DWC_MATCH->natFailures = 0;
    DWC_MATCH->playerIds[0] = 0;
    GsReport_RegisterKeyName(DWC_KEY_PID, (int)gDwcMatchPidKey);
    GsReport_RegisterKeyName(DWC_KEY_MTYPE, (int)gDwcMatchTypeKey);
    GsReport_RegisterKeyName(DWC_KEY_MRESV, (int)gDwcMatchReservationKey);
    GsReport_RegisterKeyName(DWC_KEY_MVER, (int)gDwcMatchVersionKey);
    GsReport_RegisterKeyName(DWC_KEY_EVAL, (int)gDwcMatchEvalKeyName);
}

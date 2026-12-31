/* The same code as in Europe; only the record of the match is 8 bytes shorter here. */
#include "../game/buddy_profiles.h"
#include "../game/dwc_match.h"
#include "../game/datagrams.h"

/* Judges a reservation from `profileId` and returns the command to answer with. In a match of type
 * JOIN the result is never set. */
unsigned char DwcMatch_EvaluateMatchRequest(int profileId, int address, int port, int matchType, int moved) {
    unsigned char result;

    switch (DWC_MATCH->matchType) {
    case DWC_MATCH_FRIENDS:
        if (Gp_IsBuddy(DWC_MATCH->gpConnection, profileId) == 0) {
            result = DWC_CMD_NONE;
            break;
        }
        if (DwcMatch_HasListedFriend(profileId) == 0) {
            result = DWC_CMD_RESERVE_DENY;
            break;
        }
    case DWC_MATCH_ANYBODY:
        if (matchType != DWC_MATCH->matchType || DWC_MATCH->isCancelling != 0 ||
            DWC_MATCH->memberCount == DWC_MATCH->maxMembers ||
            (DWC_MATCH->isReserved != 0 &&
             DWC_MATCH->reservedProfileId == DWC_MATCH->ownProfileId)) {
            result = DWC_CMD_RESERVE_DENY;
            if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY &&
                DWC_MATCH->report->isChangePending == 0 && DWC_MATCH->isReserved != 0 &&
                DWC_MATCH->reservedProfileId == DWC_MATCH->ownProfileId) {
                GsReport_ReportStateChange(DWC_MATCH->report);
            }
            break;
        }
        if (!((DWC_MATCH->state == DWC_STATE_SEARCH || DWC_MATCH->state == DWC_STATE_RESERVE) &&
              (DWC_MATCH->publicAddress != 0 || DWC_MATCH->publicPort != 0) &&
              (address != 0 || port != 0))) {
            result = DWC_CMD_RESERVE_WAIT;
            break;
        }
        if (DWC_MATCH->requestProfileId != 0) {
            /* Two consoles asked each other: one of the two gives way. */
            if (profileId == DWC_MATCH->requestProfileId) {
                if (moved != 0 || (DWC_MATCH->ownProfileId < profileId &&
                                   profileId != DWC_MATCH->moveProfileId)) {
                    result = DWC_CMD_RESERVE_OK;
                } else {
                    result = DWC_CMD_NONE;
                }
            } else {
                if (moved != 0 || (DWC_MATCH->ownProfileId < profileId &&
                                   DWC_MATCH->moveProfileId == 0)) {
                    if (DwcMatch_CheckCommandResult(
                            DwcMatch_CancelPeerRequest(DWC_MATCH->requestProfileId)) != 0) {
                        return DWC_CMD_NONE;
                    }
                    result = DWC_CMD_RESERVE_OK;
                } else {
                    result = DWC_CMD_RESERVE_DENY;
                }
            }
        } else {
            result = DWC_CMD_RESERVE_OK;
        }
        break;
    case DWC_MATCH_HOST:
        if (Gp_IsBuddy(DWC_MATCH->gpConnection, profileId) == 0) {
            result = DWC_CMD_NONE;
            break;
        }
        if (!(matchType == DWC_MATCH_JOIN && DWC_MATCH->memberCount != DWC_MATCH->maxMembers)) {
            result = DWC_CMD_RESERVE_DENY;
            break;
        }
        if (gDwcMatchOnce.isEnabled == 1 && gDwcMatchOnce.isDone == 1) {
            result = DWC_CMD_HOST_DONE;
            break;
        }
        if (!(DWC_MATCH->state == DWC_STATE_HOSTING &&
              (DWC_MATCH->publicAddress != 0 || DWC_MATCH->publicPort != 0) &&
              (address != 0 || port != 0))) {
            result = DWC_CMD_RESERVE_WAIT;
            break;
        }
        result = DWC_CMD_RESERVE_OK;
        break;
    }
    return result;
}

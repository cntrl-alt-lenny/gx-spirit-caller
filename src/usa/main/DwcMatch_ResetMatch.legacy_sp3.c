#include <nitro/mi.h>

#include "../game/dwc_match.h"

extern unsigned int Dwc_GetRandomValue(unsigned int limit);

/* Clears the work area. `mode` 2: keeps the match and its peers (a host or a join goes back to
 * waiting); 1: forgets the peers (ANYBODY and FRIENDS go to a search state, but the search itself
 * is not started here); else clears the match type too. */
void DwcMatch_ResetMatch(int mode) {
    DWC_MATCH->connectRetries = 0;
    DWC_MATCH->cookieRepeats = 0;
    DWC_MATCH->cookieHigh = Dwc_GetRandomValue(0x10000);
    DWC_MATCH->lastCookie = 0;
    /* The ticks are cleared through a local, in blocks of their own, as the code needs to match. */
    {
        DwcMatchWork *work = DWC_MATCH;
        work->natFailTick = 0;
    }
    {
        DwcMatchWork *work = DWC_MATCH;
        work->connectWaitTick = 0;
    }
    DWC_MATCH->introducedCount = 0;
    DWC_MATCH->isCancelling = 0;
    DWC_MATCH->reserveRetries = 0;
    DWC_MATCH->syncRetries = 0;
    DWC_MATCH->dropRetries = 0;
    DWC_MATCH->waitCount = 0;
    DWC_MATCH->closeState = 0;
    DWC_MATCH->dropWait = 0;
    DWC_MATCH->queryPort = 0;
    DWC_MATCH->queryAddress = 0;
    {
        DwcMatchWork *work = DWC_MATCH;
        work->controlTick = 0;
    }
    {
        DwcMatchWork *work = DWC_MATCH;
        work->restartTick = 0;
    }
    Fill32(0, &DWC_MATCH->resend, sizeof(DwcMatchResend));

    if (mode == 2) {
        DwcMatchWork *work = DWC_MATCH;
        DwcMatchWork *source = DWC_MATCH;

        work->memberCount = source->peerCount;
        if (DWC_MATCH->matchType == DWC_MATCH_JOIN) {
            DwcMatch_SetState(DWC_STATE_WAIT_HOST);
            return;
        }
        if (DWC_MATCH->matchType != DWC_MATCH_HOST) {
            return;
        }
        DwcMatch_SetState(DWC_STATE_HOSTING);
        return;
    }

    DWC_MATCH->peerCount = 0;
    DWC_MATCH->maskedPeerCount = 0;
    DWC_MATCH->memberCount = 0;
    DWC_MATCH->isReserved = 0;
    DWC_MATCH->reservedProfileId = 0;
    DWC_MATCH->queryWait = 0;
    DWC_MATCH->friendCursor = 0;
    DWC_MATCH->latency = 0;
    DWC_MATCH->reserveDeferred = 0;
    {
        DwcMatchWork *work = DWC_MATCH;
        work->deferTick = 0;
    }
    DWC_MATCH->replyTimeout = 0;
    {
        DwcMatchWork *work = DWC_MATCH;
        work->replyTick = 0;
    }
    DWC_MATCH->syncMask = 0;
    DWC_MATCH->requestProfileId = 0;
    DWC_MATCH->moveProfileId = 0;
    DWC_MATCH->playerMask = 0;
    Fill32(0, DWC_MATCH->peerAddresses, sizeof(DWC_MATCH->peerAddresses));
    MIi_CpuClear16(0, DWC_MATCH->peerPorts, sizeof(DWC_MATCH->peerPorts));
    Fill32(0, DWC_MATCH->profileIds, sizeof(DWC_MATCH->profileIds));
    Fill32(0, &DWC_MATCH->nat, sizeof(DwcMatchNat));
    Fill32(0, DWC_MATCH->connectAddresses, sizeof(DWC_MATCH->connectAddresses));
    MIi_CpuClear16(0, DWC_MATCH->connectPorts, sizeof(DWC_MATCH->connectPorts));
    MI_CpuFill8(DWC_MATCH->playerIds, 0, sizeof(DWC_MATCH->playerIds));
    Fill32(0, &DWC_MATCH->move, sizeof(DwcMatchMove));

    if (mode == 1) {
        if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY) {
            DwcMatch_SetState(DWC_STATE_SEARCH);
            return;
        }
        if (DWC_MATCH->matchType != DWC_MATCH_FRIENDS) {
            return;
        }
        DwcMatch_SetState(DWC_STATE_RESERVE);
        return;
    }

    DWC_MATCH->matchType = DWC_MATCH_ANYBODY;
    DWC_MATCH->maxMembers = 0;
    DWC_MATCH->stopReportingRequested = 0;
    DWC_MATCH->subjectProfileId = 0;
    DWC_MATCH->relaxFriendChecks = 0;
    DWC_MATCH->closeRequested = 0;
    DWC_MATCH->pingRetries = 0;
    {
        DwcMatchWork *work = DWC_MATCH;
        work->hostSeenTick = 0;
    }
    DWC_MATCH->newPeerCallback = 0;
    DWC_MATCH->newPeerArg = 0;
}

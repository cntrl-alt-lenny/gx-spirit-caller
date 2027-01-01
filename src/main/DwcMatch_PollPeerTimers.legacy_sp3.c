#include <nitro/os_time.h>

#include "game/dwc_match.h"

/* Matching option 0: once enough players are in and the time has run out, asks the peers whether
 * to start with them. */
void DwcMatch_PollPeerTimers(void) {
    DwcMatchTimeout *timeout;
    DwcMatchWork *work;
    int mask;
    unsigned int pollCount;
    int i;

    if (gDwcMatchTimer == 0) {
        return;
    }
    if (gDwcMatchTimer->isEnabled == 0) {
        return;
    }
    if (DWC_MATCH->matchType == DWC_MATCH_HOST) {
        return;
    }
    if (DWC_MATCH->matchType == DWC_MATCH_JOIN) {
        return;
    }
    if (DWC_MATCH->state == DWC_STATE_POLL_TIMEOUT) {
        mask = DwcMatch_GetPeerMask(0);
        timeout = gDwcMatchTimer;
        if (timeout->repliedMask == mask) {
            if (timeout->expiredMask == mask) {
                /* Every peer agrees: the match is full with those that are here. */
                work = DWC_MATCH;
                work->maxMembers = DWC_MATCH->peerCount;
                work = DWC_MATCH;
                work->introducedCount = DWC_MATCH->peerCount - 1;
                DwcMatch_AdvancePeerSetup(DWC_SETUP_NEXT_PEER);
                return;
            }
            timeout->pollTick = OS_GetTick();
            timeout->repliedMask = 0;
            if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY) {
                DwcMatch_SetState(DWC_STATE_SEARCH);
                DWC_MATCH->queryWait = 2;
                work = DWC_MATCH;
                work->queryWaitTick = OS_GetTick();
                return;
            }
            DwcMatch_SetState(DWC_STATE_RESERVE);
            DwcMatch_RequestNextFriendMatch(1, 0, 0);
            return;
        }
        pollCount = timeout->pollCount;
        if (DWC_TICKS_TO_MSEC(OS_GetTick() - timeout->pollTick) <
            (unsigned long long)(int)(pollCount * 6000)) {
            return;
        }
        if (pollCount > 5) {
            DwcMatch_ResetActiveTimer(1);
            DwcMatch_CloseAllPeers();
            DwcMatch_CancelOrRestartMatch(1);
            return;
        }
        for (i = 1; i <= DWC_MATCH->peerCount; i++) {
            if (!(gDwcMatchTimer->repliedMask & (1 << DWC_MATCH->playerIds[i]))) {
                if (DwcMatch_CheckCommandResult(DwcMatch_SendMatchCommand(
                        DWC_CMD_POLL_TIMEOUT, DWC_MATCH->profileIds[i],
                        DWC_MATCH->peerAddresses[i], DWC_MATCH->peerPorts[i], 0, 0))) {
                    return;
                }
            }
        }
        gDwcMatchTimer->pollCount++;
        return;
    }
    if (DWC_MATCH->state != DWC_STATE_RESERVE && DWC_MATCH->state != DWC_STATE_SEARCH) {
        return;
    }
    timeout = gDwcMatchTimer;
    if (DWC_MATCH->peerCount < timeout->minPlayers - 1) {
        return;
    }
    if (timeout->pollCount == 0 &&
        (timeout = *(DwcMatchTimeout **)&gDwcMatchTimer,
         DWC_TICKS_TO_MSEC(OS_GetTick() - timeout->startTick) >= timeout->timeout)) {
    } else {
        if (timeout->pollCount == 0) {
            return;
        }
        timeout = gDwcMatchTimer;
        if (DWC_TICKS_TO_MSEC(OS_GetTick() - timeout->pollTick) < (timeout->timeout >> 2)) {
            return;
        }
    }
    if (DWC_MATCH->requestProfileId != 0) {
        if (DwcMatch_CheckCommandResult(DwcMatch_CancelPeerRequest(DWC_MATCH->requestProfileId))) {
            return;
        }
    }
    DwcMatch_SetState(DWC_STATE_POLL_TIMEOUT);
    for (i = 1; i <= DWC_MATCH->peerCount; i++) {
        if (DwcMatch_CheckCommandResult(DwcMatch_SendMatchCommand(
                DWC_CMD_POLL_TIMEOUT, DWC_MATCH->profileIds[i], DWC_MATCH->peerAddresses[i],
                DWC_MATCH->peerPorts[i], 0, 0))) {
            return;
        }
    }
    timeout = gDwcMatchTimer;
    timeout->pollTick = OS_GetTick();
    timeout->pollCount = 1;
}

#include "game/dwc_peers.h"
#include "game/dwc_search.h"
#include "game/dwc_status.h"
#include "game/nat_session.h"
#include "game/peer_socket.h"
#include <nitro/os_time.h>

#include "game/dwc_match.h"
#include "game/dwc_errors.h"

extern int GsBrowser_UpdateBrowser(struct GsBrowser *browser);

/* Time-outs; DWC_TICKS_TO_MSEC gives the time that has passed. */
#define WAIT_PER_PLAYER_MS 3000
#define CONNECT_TIMEOUT_MS 25000
#define COMMAND_TIMEOUT_MS 6000
#define FRIEND_ANSWER_TIMEOUT_MS 19000 /* to DWC_CMD_RESERVE_OK, unless anybody may play */
#define INTRODUCE_TIMEOUT_MS 30000
#define HOST_SILENT_MS 30000
#define NAT_FAIL_WAIT_MS 10000
#define RESTART_WAIT_MS 3000

/* Runs the matching: the time-outs of the current state, then the network objects. With
 * `runMatchLogic` 0 only the server entry and the socket are kept alive. The copies a to e of
 * DWC_MATCH are only there to match. */
void DwcMatch_UpdateMatch(int runMatchLogic) {
    unsigned long long now;
    unsigned int delay;
    DwcMatchWork *a;
    DwcMatchWork *b;
    DwcMatchWork *c;
    DwcMatchWork *d;
    DwcMatchWork *e;

    if (!DWC_MATCH) {
        return;
    }
    if (Dwc_HasError()) {
        return;
    }
    if (runMatchLogic == 0) {
        if (DWC_MATCH->report) {
            GsReport_UpdateReporting(DWC_MATCH->report);
        }
        if (!DWC_MATCH->socket) {
            return;
        }
        Gt2_UpdateSocket(*DWC_MATCH->socket);
        return;
    }
    if (DWC_MATCH->state == DWC_STATE_NONE) {
        return;
    }
    switch (DWC_MATCH->state) {
    case DWC_STATE_RESERVE:
        if (DWC_MATCH->replyTimeout) {
            now = OS_GetTick();
            a = DWC_MATCH;
            b = DWC_MATCH;
            if (DWC_TICKS_TO_MSEC(now - a->replyTick) > b->replyTimeout) {
                DWC_MATCH->replyTimeout = 0;
                if (DWC_MATCH->matchType == DWC_MATCH_JOIN) {
                    DWC_MATCH->reserveRetries++;
                    if (DWC_MATCH->reserveRetries > 5) {
                        DwcMatch_Fail(DWC_ERROR_NETWORK, DWC_DETAIL_HOST_LOST);
                        return;
                    }
                    if (DwcMatch_CheckCommandResult(
                            DwcMatch_RequestMatch(DWC_MATCH->profileIds[0], 0))) {
                        return;
                    }
                } else {
                    if (DwcMatch_RetrySearch(0) == 0) {
                        return;
                    }
                }
            }
        }
        if (DWC_MATCH->reserveDeferred) {
            delay = DWC_MATCH->peerCount * WAIT_PER_PLAYER_MS + WAIT_PER_PLAYER_MS;
            now = OS_GetTick();
            if (DWC_TICKS_TO_MSEC(now - DWC_MATCH->deferTick) >= delay) {
                if (DwcMatch_CheckCommandResult(DwcMatch_RequestMatch(DWC_MATCH->profileIds[0], 0))) {
                    return;
                }
            }
        }
        break;
    case DWC_STATE_WAIT_LISTED:
    case DWC_STATE_SEARCH:
    case DWC_STATE_QUERY_PEER:
        if (DWC_MATCH->queryWait > 0) {
            if (DWC_MATCH->state == DWC_STATE_SEARCH) {
                delay = DWC_MATCH->peerCount * WAIT_PER_PLAYER_MS + WAIT_PER_PLAYER_MS;
            } else {
                if (DWC_MATCH->queryWait == 1) {
                    delay = 1000;
                } else {
                    delay = 3000;
                }
            }
            now = OS_GetTick();
            if (DWC_TICKS_TO_MSEC(now - DWC_MATCH->queryWaitTick) > delay) {
                if (DwcMatch_CheckBrowserResult(
                        DwcMatch_QueryServers(DWC_MATCH->requestProfileId))) {
                    return;
                }
                DWC_MATCH->queryWait = 0;
            }
        }
        break;
    case DWC_STATE_CONNECT:
        if (DWC_MATCH->connectWaitTick != 0) {
            now = OS_GetTick();
            if (DWC_TICKS_TO_MSEC(now - DWC_MATCH->connectWaitTick) > CONNECT_TIMEOUT_MS) {
                DWC_MATCH->connectWaitTick = 0;
                if (DwcMatch_RestartOrFail(DWC_MATCH->profileIds[0]) == 0) {
                    return;
                }
            }
        } else if (DWC_MATCH->resend.command == DWC_CMD_CONNECT_DIRECT) {
            now = OS_GetTick();
            if (DWC_TICKS_TO_MSEC(now - DWC_MATCH->resend.tick) > COMMAND_TIMEOUT_MS) {
                DWC_MATCH->resend.retries++;
                if (DWC_MATCH->resend.retries > 5) {
                    DwcMatch_ClearPendingCommand();
                    if (DwcMatch_RestartOrFail(DWC_MATCH->profileIds[0]) == 0) {
                        return;
                    }
                } else {
                    a = DWC_MATCH;
                    b = DWC_MATCH;
                    c = DWC_MATCH;
                    d = DWC_MATCH;
                    e = DWC_MATCH;
                    if (DwcMatch_CheckCommandResult(DwcMatch_SendMatchCommand(
                            DWC_CMD_CONNECT_DIRECT, a->resend.profileId, b->resend.address,
                            c->resend.port, d->resend.values, e->resend.count))) {
                        return;
                    }
                }
            }
        }
        break;
    case DWC_STATE_ACCEPT_NAT:
        if (DWC_MATCH->resend.command == DWC_CMD_RESERVE_OK) {
            if ((DWC_MATCH->matchType == DWC_MATCH_ANYBODY &&
                 (now = OS_GetTick(),
                  DWC_TICKS_TO_MSEC(now - DWC_MATCH->resend.tick) > COMMAND_TIMEOUT_MS)) ||
                (DWC_MATCH->matchType != DWC_MATCH_ANYBODY &&
                 (now = OS_GetTick(),
                  DWC_TICKS_TO_MSEC(now - DWC_MATCH->resend.tick) > FRIEND_ANSWER_TIMEOUT_MS))) {
                DwcMatch_ClearPendingCommand();
                a = DWC_MATCH;
                if (DwcMatch_RecoverPeerFailure(a->profileIds[DWC_MATCH->peerCount + 1]) == 0) {
                    return;
                }
            }
        }
        break;
    case DWC_STATE_INTRODUCE:
        if (DWC_MATCH->resend.command == DWC_CMD_PEER_ENTRY) {
            now = OS_GetTick();
            if (DWC_TICKS_TO_MSEC(now - DWC_MATCH->resend.tick) > INTRODUCE_TIMEOUT_MS) {
                DWC_MATCH->resend.retries++;
                /* True unless the count wraps, so the entry is not sent again. */
                if (DWC_MATCH->resend.retries != 0) {
                    DwcMatch_ClearPendingCommand();
                    if (DWC_MATCH->matchType == DWC_MATCH_HOST) {
                        a = DWC_MATCH;
                        if (DwcMatch_RecoverPeerFailure(a->profileIds[DWC_MATCH->peerCount]) == 0) {
                            return;
                        }
                    } else {
                        DwcMatch_RestartPeerMatch();
                    }
                } else {
                    a = DWC_MATCH;
                    b = DWC_MATCH;
                    c = DWC_MATCH;
                    d = DWC_MATCH;
                    e = DWC_MATCH;
                    if (DwcMatch_CheckCommandResult(DwcMatch_SendMatchCommand(
                            DWC_CMD_PEER_ENTRY, a->resend.profileId, b->resend.address,
                            c->resend.port, d->resend.values, e->resend.count))) {
                        return;
                    }
                }
            }
        }
        break;
    case DWC_STATE_WAIT_HOST:
        if (Dwc_GetSessionState() == DWC_SESSION_MATCHING) {
            now = OS_GetTick();
            if (DWC_TICKS_TO_MSEC(now - DWC_MATCH->hostSeenTick) > HOST_SILENT_MS) {
                if (DWC_MATCH->pingRetries >= 5) {
                    if (DwcMatch_RestartOrFail(DWC_MATCH->profileIds[0]) == 0) {
                        return;
                    }
                } else {
                    a = DWC_MATCH;
                    b = DWC_MATCH;
                    c = DWC_MATCH;
                    if (DwcMatch_CheckCommandResult(DwcMatch_SendMatchCommand(
                            DWC_CMD_PING, a->profileIds[0], b->peerAddresses[0],
                            c->peerPorts[0], 0, 0))) {
                        return;
                    }
                    DWC_MATCH->pingRetries++;
                    a = DWC_MATCH;
                    a->hostSeenTick = OS_GetTick() - 0xbfc4c6; /* 24 s: ping again in 6 s */
                }
            }
        }
        break;
    }
    if (DWC_MATCH->state == DWC_STATE_ACCEPT_NAT || DWC_MATCH->state == DWC_STATE_NAT) {
        if (DWC_MATCH->natFailTick != 0) {
            now = OS_GetTick();
            if (DWC_TICKS_TO_MSEC(now - DWC_MATCH->natFailTick) > NAT_FAIL_WAIT_MS) {
                DwcMatch_HandleNatResult(NAT_RESULT_NO_PEER, 0, 0, &DWC_MATCH->nat);
            }
        }
    }
    if (DWC_MATCH->browser) {
        GsBrowser_UpdateBrowser(DWC_MATCH->browser);
    }
    DwcMatch_UpdateReporting(DWC_MATCH->report);
    GsNat_UpdateNegotiations();
    if (DWC_MATCH->socket) {
        Gt2_UpdateSocket(*DWC_MATCH->socket);
    }
    if (DWC_MATCH->state == DWC_STATE_RESTART_WAIT) {
        now = OS_GetTick();
        if (DWC_TICKS_TO_MSEC(now - DWC_MATCH->restartTick) > RESTART_WAIT_MS) {
            if (DwcMatch_RetryMatch()) {
                return;
            }
        }
    }
    if (!DwcMatch_CheckSyncTimeouts()) {
        return;
    }
    if (!DwcMatch_CheckPeerCommandTimeouts()) {
        return;
    }
    DwcMatch_PollPeerTimers();
    if (!DWC_MATCH->closeRequested) {
        return;
    }
    if (DWC_MATCH->state != DWC_STATE_HOSTING) {
        return;
    }
    a = DWC_MATCH;
    a->maxMembers = DWC_MATCH->peerCount;
    DwcMatch_PublishHostCapacity();
    DWC_MATCH->closeRequested = 0;
    if (!DWC_MATCH->closedCallback) {
        return;
    }
    a = DWC_MATCH;
    a->closedCallback(DWC_MATCH->closedArg);
}

/* The same code as in Europe; only the record of the match is 8 bytes shorter here. */
#include "../game/datagrams.h"
#include "../game/dwc_friends.h"
#include "../game/dwc_peers.h"
#include "../game/nat_session.h"
#include "../game/status_text.h"
#include <nitro/os_time.h>

#include "../game/dwc_match.h"
#include "../game/status_text.h"

extern void GsBrowser_ClearServers(struct GsBrowser *browser);
extern void GsBrowser_FreeBrowser(struct GsBrowser *browser);

/* Goes on with a match. `action`: 0 tell the newest peer about the next of the others; after the
 * last one, start the sync (a host, or once maxMembers peers are in) or go on searching; 1 this
 * console connected to a peer; 2 a peer connected to this console; 3 the last peer entry
 * arrived; 4 the match is complete. */
void DwcMatch_AdvancePeerSetup(unsigned int action) {
    int values[5];
    int count = 3;
    int clearServers = 0;
    int i;

    switch (action) {
    case 0:
        if (DWC_MATCH->introducedCount < DWC_MATCH->peerCount - 1) {
            DwcMatch_SetState(DWC_STATE_INTRODUCE);
            values[0] = DWC_MATCH->profileIds[DWC_MATCH->introducedCount + 1];
            values[1] = DWC_MATCH->introducedCount + 1;
            values[2] = DWC_MATCH->playerIds[DWC_MATCH->introducedCount + 1];
            values[3] = DWC_MATCH->peerAddresses[DWC_MATCH->introducedCount + 1];
            values[4] = DWC_MATCH->peerPorts[DWC_MATCH->introducedCount + 1];
            count = 5;
        } else {
            DWC_MATCH->isReserved = 0;
            DWC_MATCH->reservedProfileId = 0;
            GsReport_ReportStateChange(DWC_MATCH->report);
            if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY) {
                DwcMatch_SetState(DWC_STATE_SEARCH);
            } else if (DWC_MATCH->matchType == DWC_MATCH_FRIENDS) {
                DwcMatch_SetState(DWC_STATE_RESERVE);
            } else {
                DwcMatch_SetState(DWC_STATE_HOSTING);
            }
            DWC_MATCH->introducedCount = 0;
            if (DWC_MATCH->matchType == DWC_MATCH_HOST ||
                DWC_MATCH->peerCount == DWC_MATCH->maxMembers) {
                if (DWC_MATCH->matchType == DWC_MATCH_HOST) {
                    DWC_MATCH->subjectProfileId = DWC_MATCH->profileIds[DWC_MATCH->peerCount];
                } else {
                    DWC_MATCH->subjectProfileId = 0;
                    DWC_MATCH->profileIds[0] = DWC_MATCH->ownProfileId;
                }
                DwcMatch_SetState(DWC_STATE_SYNC);
                DWC_MATCH->syncMask = 0;
                for (i = 1; i <= DWC_MATCH->peerCount; i++) {
                    DwcMatch_SendControlData(DWC_MATCH->playerIds[i], DWC_CONTROL_SYNC);
                }
            } else {
                values[0] = 0;
                values[1] = DWC_MATCH->peerCount;
                values[2] = DWC_MATCH->playerIds[DWC_MATCH->peerCount];
                if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY) {
                    DwcMatchWork *work;

                    DWC_MATCH->queryWait = 2;
                    work = DWC_MATCH;
                    work->queryWaitTick = OS_GetTick();
                } else if (DWC_MATCH->matchType == DWC_MATCH_FRIENDS) {
                    DwcMatch_RequestNextFriendMatch(1, 0, 0);
                    if (DWC_MATCH->relaxFriendChecks == 0 && DWC_MATCH->peerCount >= 2) {
                        if (DWC_MATCH->friendMask !=
                            (DwcMatch_GetPeerMask(0) &
                             ~(1 << DWC_MATCH->playerIds[DWC_MATCH->peerCount]))) {
                            DwcMatch_RestartPeerMatch();
                            break;
                        }
                    }
                }
            }
            if (DWC_MATCH->matchType != DWC_MATCH_HOST) {
                clearServers = 1;
            }
        }
        if (DWC_MATCH->state != DWC_STATE_SYNC) {
            if (DwcMatch_CheckCommandResult(DwcMatch_SendMatchCommand(
                    DWC_CMD_PEER_ENTRY, DWC_MATCH->profileIds[DWC_MATCH->peerCount],
                    DWC_MATCH->peerAddresses[DWC_MATCH->peerCount],
                    DWC_MATCH->peerPorts[DWC_MATCH->peerCount], values, count)) != 0) {
                return;
            }
            DWC_MATCH->resend.retries = 0;
        }
        break;
    case 1:
        DwcMatch_SetState(DWC_STATE_WAIT_HOST);
        if (DWC_MATCH->matchType == DWC_MATCH_JOIN) {
            DWC_MATCH->subjectProfileId = DWC_MATCH->profileIds[DWC_MATCH->peerCount];
        }
        clearServers = 1;
        break;
    case 2:
        DwcMatch_SetState(DWC_STATE_WAIT_HOST);
        if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY ||
            DWC_MATCH->matchType == DWC_MATCH_FRIENDS) {
            DWC_MATCH->isReserved = 1;
            DWC_MATCH->reservedProfileId = DWC_MATCH->ownProfileId;
        }
        DwcMatch_ResetHostPingTimer();
        if (DWC_MATCH->peerCount > 1) {
            if (DwcMatch_CheckCommandResult(DwcMatch_SendMatchCommand(
                    DWC_CMD_PEER_ENTRY_ACK, DWC_MATCH->profileIds[0],
                    DWC_MATCH->peerAddresses[0], DWC_MATCH->peerPorts[0],
                    &DWC_MATCH->profileIds[DWC_MATCH->peerCount - 1], 1)) != 0) {
                return;
            }
        }
        break;
    case 3:
        DwcMatch_SetState(DWC_STATE_WAIT_HOST);
        DwcMatch_ResetHostPingTimer();
        DWC_MATCH->subjectProfileId = 0;
        clearServers = 1;
        break;
    case 4:
        if (DWC_MATCH->matchType != DWC_MATCH_HOST) {
            DwcFriends_SetPresence(2, gDwcEmptyStatusText, 0);
        }
        {
            int self = DWC_MATCH->subjectProfileId == 0;
            int friendIndex;
            DwcMatchWork *work = DWC_MATCH;

            friendIndex = DwcFriends_FindFriendIndex(DWC_MATCH->subjectProfileId);
            work->matchedCallback(0, 0, self, 0, friendIndex, DWC_MATCH->matchedArg);
        }
        if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY ||
            DWC_MATCH->matchType == DWC_MATCH_FRIENDS) {
            DwcMatch_StopSearch();
        } else {
            if (DWC_MATCH->browser != 0) {
                GsBrowser_FreeBrowser(DWC_MATCH->browser);
                DWC_MATCH->browser = 0;
            }
            GsNat_FreeNegotiations();
            if (DWC_MATCH->matchType == DWC_MATCH_HOST) {
                if (DwcMatch_CheckGpResult(DwcMatch_PublishHostCapacity()) != 0) {
                    return;
                }
                if (gDwcMatchOnce.isEnabled == 1) {
                    gDwcMatchOnce.isDone = 1;
                }
                DwcMatch_SetState(DWC_STATE_HOSTING);
            } else {
                DwcMatch_SetState(DWC_STATE_WAIT_HOST);
            }
            DWC_MATCH->subjectProfileId = 0;
        }
        DWC_MATCH->isCancelling = 0;
        break;
    }
    if (clearServers && DWC_MATCH->matchType != DWC_MATCH_JOIN) {
        GsBrowser_ClearServers(DWC_MATCH->browser);
    }
}

/* The same code as in Europe; only the record of the match is 8 bytes shorter here. */
#include "../game/dwc_friends.h"
#include "../game/dwc_search.h"
#include "../game/peer_socket.h"
#include <nitro/os_time.h>

#include "../game/dwc_match.h"

extern int Dwc_GetSessionState(void);
extern int Dwc_ClosePlayerConnection(int playerId);
struct Gt2Socket;
extern void Gt2_CloseAllConnections(struct Gt2Socket *socket);
extern void GsNat_CancelNegotiation(int cookie);
extern void GsReport_ReportStateChange(struct GsReport *report);
struct GsServer;
extern struct GsServer *GsBrowser_GetServer(struct GsBrowser *browser, int index);

/* values[0] of DWC_CMD_RESERVE_DENY: the host has no place left. */
#define DWC_DENY_FULL 16

/* Acts on a match command from `profileId`; `address` and `port` are the sender's, when it came
 * through the server list. For reservations outside an open match, data[1] and data[2] supply them.
 * Returns 0 when the matching has failed. */
int DwcMatch_HandleMatchCommand(int command, int profileId, int address, int port, int *data,
                                int count) {
    int values[64];
    int newProfileId;
    DwcNatAddress peer;
    int valueCount = 0;
    int i;
    int friendIndex;
    int socketHandle;
    int peerPlayerId;
    int playerBit;
    int index;
    unsigned char newPlayerId;
    unsigned char reply;
    DwcMatchWork *work;
    DwcMatchWork *portWork;
    DwcMatchTimeout *timeout;

    if (DWC_MATCH == 0 || DWC_MATCH->state == DWC_STATE_NONE) {
        return 1;
    }
    if (Dwc_GetSessionState() == DWC_SESSION_MATCHING && DWC_MATCH->state == DWC_STATE_WAIT_HOST &&
        profileId == DWC_MATCH->profileIds[0]) {
        DwcMatch_ResetHostPingTimer();
    }
    switch (command) {
    case DWC_CMD_RESERVE:
    case DWC_CMD_RESERVE_MOVED:
        if (DWC_MATCH->matchType != DWC_MATCH_ANYBODY) {
            address = data[1];
            port = (unsigned short)data[2];
        }
        reply = DwcMatch_EvaluateMatchRequest(profileId, address, port, data[0],
                              command == DWC_CMD_RESERVE_MOVED);
        if (reply == DWC_CMD_RESERVE_OK) {
            DWC_MATCH->friendMask = 0;
            if (DwcMatch_CheckCommandResult(DwcMatch_StartAddingClient(profileId, address, port))) {
                return 0;
            }
            if (DWC_MATCH->matchType == DWC_MATCH_HOST && DWC_MATCH->newPeerCallback != 0) {
                work = DWC_MATCH;
                friendIndex = DwcFriends_FindFriendIndex(profileId);
                work->newPeerCallback(friendIndex, DWC_MATCH->newPeerArg);
            }
            values[0] = DWC_MATCH->memberCount;
            for (valueCount = 1; valueCount <= DWC_MATCH->memberCount; valueCount++) {
                values[valueCount] = DWC_MATCH->profileIds[valueCount];
            }
            values[valueCount++] = DWC_MATCH->publicAddress;
            values[valueCount++] = DWC_MATCH->publicPort;
            DwcMatch_SetState(DWC_STATE_ACCEPT_NAT);
        } else if (reply == DWC_CMD_RESERVE_DENY) {
            if (DWC_MATCH->maxMembers != 0) {
                work = DWC_MATCH;
                if (work->memberCount == DWC_MATCH->maxMembers &&
                    DWC_MATCH->matchType == DWC_MATCH_HOST) {
                    values[0] = DWC_DENY_FULL;
                    valueCount = 1;
                }
            }
        }
        if (reply != DWC_CMD_NONE &&
            DwcMatch_CheckCommandResult(DwcMatch_SendMatchCommand(reply, profileId, address, port,
                                                                  values, valueCount))) {
            return 0;
        }
        break;
    case DWC_CMD_RESERVE_OK:
        if (DWC_MATCH->state != DWC_STATE_RESERVE ||
            profileId != DWC_MATCH->requestProfileId) {
            break;
        }
        DWC_MATCH->moveProfileId = 0;
        DWC_MATCH->waitCount = 0;
        DWC_MATCH->replyTimeout = 0;
        DWC_MATCH->reserveDeferred = 0;
        /* data: member count, their profile ids, the host's address and port. */
        DWC_MATCH->peerAddresses[0] = *(data + data[0] + 1);
        DWC_MATCH->peerPorts[0] = *(data + data[0] + 2);
        DWC_MATCH->queryAddress = *(data + data[0] + 1);
        DWC_MATCH->queryPort = *(data + data[0] + 2);
        if (DWC_MATCH->matchType == DWC_MATCH_FRIENDS) {
            if (DwcMatch_PassesFriendFilter(data + 1, data[0])) {
                if (DWC_MATCH->peerCount != 0) {
                    DwcMatch_StoreSenderIdList(profileId, (unsigned int *)data);
                }
            } else {
                if (DwcMatch_CheckCommandResult(DwcMatch_CancelPeerRequest(profileId))) {
                    return 0;
                }
                if (DwcMatch_CheckCommandResult(
                        DwcMatch_RequestNextFriendMatch(0, 0, profileId))) {
                    return 0;
                }
                break;
            }
        }
        if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY) {
            if (DWC_MATCH->peerCount != 0) {
                DwcMatch_StoreSenderIdList(profileId, (unsigned int *)data);
                if (DwcMatch_CheckCommandResult(DwcMatch_SendHostChangeAndDisconnect())) {
                    return 0;
                }
            }
            DwcMatch_SetState(DWC_STATE_NAT);
            if (DwcMatch_CheckNatResult(DwcMatch_StartPeerConnection(
                    0, 0, GsBrowser_GetServer(DWC_MATCH->browser, 0)))) {
                return 0;
            }
        } else {
            DwcMatch_SetState(DWC_STATE_QUERY_PEER);
            if (DwcMatch_CheckBrowserResult(DwcMatch_QueryServers(profileId))) {
                return 0;
            }
        }
        break;
    case DWC_CMD_RESERVE_DENY:
        if (DWC_MATCH->state != DWC_STATE_RESERVE ||
            profileId != DWC_MATCH->requestProfileId) {
            break;
        }
        if (count > 0 && data[0] == DWC_DENY_FULL) {
            DwcMatch_Fail(13, 0);
            return 0;
        }
        return DwcMatch_RetrySearch((void *)DWC_MATCH->requestProfileId);
    case DWC_CMD_RESERVE_WAIT:
        if (DWC_MATCH->state != DWC_STATE_RESERVE ||
            profileId != DWC_MATCH->requestProfileId) {
            break;
        }
        work = DWC_MATCH;
        work->replyTick = OS_GetTick();
        if ((DWC_MATCH->moveProfileId != 0 && DWC_MATCH->waitCount < 16) ||
            DWC_MATCH->matchType == DWC_MATCH_JOIN) {
            DWC_MATCH->reserveDeferred = 1;
            work = DWC_MATCH;
            work->deferTick = OS_GetTick();
            if (DWC_MATCH->matchType != DWC_MATCH_JOIN) {
                DWC_MATCH->waitCount++;
            }
        } else {
            DWC_MATCH->moveProfileId = 0;
            DWC_MATCH->waitCount = 0;
            if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY) {
                DwcMatch_SetState(DWC_STATE_SEARCH);
                DWC_MATCH->queryWait = 1;
                work = DWC_MATCH;
                work->queryWaitTick = OS_GetTick();
            } else if (DWC_MATCH->matchType == DWC_MATCH_FRIENDS) {
                DwcMatch_RequestNextFriendMatch(1, 0, 0);
            }
        }
        break;
    case DWC_CMD_RESERVE_CANCEL:
        if (DWC_MATCH->isReserved == 0 || profileId != DWC_MATCH->reservedProfileId) {
            break;
        }
        if (DWC_MATCH->matchType == DWC_MATCH_HOST && DWC_MATCH->peerCount == 1 &&
            profileId == DWC_MATCH->profileIds[1]) {
            Gt2_CloseAllConnections(*DWC_MATCH->socket);
        }
        if (DwcMatch_RecoverPeerFailure(profileId) == 0) {
            return 0;
        }
        break;
    case DWC_CMD_CONNECT_DIRECT: {
        /* data: the sender's local address and port. */
        unsigned short peerPort;
        unsigned int peerAddress;

        peerAddress = data[0];
        peerPort = data[1];
        if (DWC_MATCH->state == DWC_STATE_WAIT_HOST) {
            DwcMatch_SetState(DWC_STATE_NAT);
        } else {
            if (DWC_MATCH->state != DWC_STATE_NAT && DWC_MATCH->state != DWC_STATE_ACCEPT_NAT) {
                break;
            }
            if (profileId != DWC_MATCH->reservedProfileId) {
                break;
            }
        }
        DWC_MATCH->resend.command = DWC_CMD_NONE;
        work = DWC_MATCH;
        if (profileId != work->profileIds[DWC_MATCH->peerCount + 1]) {
            work = DWC_MATCH;
            work->profileIds[DWC_MATCH->peerCount + 1] = profileId;
        }
        peer.address = peerAddress;
        peer.port = ((peerPort >> 8) & 0xff) | ((peerPort << 8) & 0xff00);
        DWC_MATCH->nat.clientIndex = 1;
        socketHandle = Gt2_GetSocketHandle(*DWC_MATCH->socket);
        DwcMatch_HandleNatResult(0, socketHandle, &peer, &DWC_MATCH->nat);
        work = DWC_MATCH;
        work->connectWaitTick = 0;
        break;
    }
    case DWC_CMD_NEW_PEER:
        if (DWC_MATCH->state != DWC_STATE_WAIT_HOST || profileId != DWC_MATCH->profileIds[0]) {
            break;
        }
        newProfileId = data[0];
        newPlayerId = data[1] & 0xff;
        if (DWC_MATCH->matchType == DWC_MATCH_FRIENDS && DWC_MATCH->relaxFriendChecks == 0) {
            values[0] = DwcMatch_HasListedFriend(newProfileId);
            if (DwcMatch_CheckCommandResult(DwcMatch_SendMatchCommand(
                    DWC_CMD_FRIEND_CHECK, profileId, address, port, values, 1))) {
                return 0;
            }
        }
        work = DWC_MATCH;
        work->profileIds[DWC_MATCH->memberCount + 1] = newProfileId;
        work = DWC_MATCH;
        work->playerIds[DWC_MATCH->memberCount + 1] = newPlayerId;
        GsReport_ReportStateChange(DWC_MATCH->report);
        if (DWC_MATCH->newPeerCallback) {
            work = DWC_MATCH;
            friendIndex = DwcFriends_FindFriendIndex(newProfileId);
            work->newPeerCallback(friendIndex, DWC_MATCH->newPeerArg);
        }
        break;
    case DWC_CMD_PEER_ENTRY: {
        int playerId;
        int slot;

        if (DWC_MATCH->state != DWC_STATE_WAIT_HOST || profileId != DWC_MATCH->profileIds[0]) {
            break;
        }
        /* data: profile id, index, player id, address, port; profile id 0 ends the list and
         * gives this console's own index and player id. */
        newProfileId = data[0];
        if (newProfileId == 0) {
            int localPlayerId;

            index = data[1];
            localPlayerId = data[2];
            /* Add the index before the field offset to preserve the original store. */
            ((DwcMatchWork *)(index + (unsigned int)DWC_MATCH))->playerIds[0] = localPlayerId;
            work = DWC_MATCH;
            work->profileIds[index] = DWC_MATCH->ownProfileId;
            DwcMatch_AdvancePeerSetup(3);
            break;
        }
        playerId = data[2] & 0xff;
        slot = data[1];
        if (newProfileId == DWC_MATCH->profileIds[slot] && slot == DWC_MATCH->peerCount - 1) {
            work = DWC_MATCH;
            portWork = DWC_MATCH;
            if (DwcMatch_CheckCommandResult(DwcMatch_SendMatchCommand(
                    DWC_CMD_PEER_ENTRY_ACK, profileId, work->peerAddresses[0],
                    portWork->peerPorts[0], &newProfileId, 1))) {
                return 0;
            }
            break;
        }
        DWC_MATCH->profileIds[slot] = newProfileId;
        ((DwcMatchWork *)(slot + (unsigned int)DWC_MATCH))->playerIds[0] = playerId;
        DWC_MATCH->peerAddresses[slot] = data[3];
        DWC_MATCH->peerPorts[slot] = data[4];
        DWC_MATCH->queryAddress = data[3];
        DWC_MATCH->queryPort = data[4];
        DwcMatch_SetState(DWC_STATE_QUERY_PEER);
        if (DwcMatch_CheckBrowserResult(DwcMatch_QueryServers(newProfileId))) {
            return 0;
        }
        DWC_MATCH->replyTimeout = 0;
        DWC_MATCH->reserveDeferred = 0;
        break;
    }
    case DWC_CMD_PEER_ENTRY_ACK:
        if (DWC_MATCH->state != DWC_STATE_INTRODUCE) {
            break;
        }
        work = DWC_MATCH;
        if (data[0] != work->profileIds[DWC_MATCH->introducedCount + 1]) {
            break;
        }
        DWC_MATCH->introducedCount++;
        DwcMatch_AdvancePeerSetup(0);
        break;
    case DWC_CMD_MOVE:
        if (DWC_MATCH->state != DWC_STATE_WAIT_HOST &&
            DWC_MATCH->state != DWC_STATE_RESTART_WAIT) {
            break;
        }
        /* The first profile in DwcMatchMove is the new host. */
        if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY || DwcMatch_PassesFriendFilter(data + 1, data[0])) {
            DWC_MATCH->moveProfileId = data[1];
            DWC_MATCH->waitCount = 0;
        } else {
            DWC_MATCH->moveProfileId = 0;
        }
        if (DWC_MATCH->peerCount != 0) {
            Gt2_CloseAllConnections(*DWC_MATCH->socket);
        } else if (DwcMatch_RetryMatch()) {
            return 0;
        }
        break;
    case DWC_CMD_ABORT:
        if (profileId != DWC_MATCH->profileIds[0]) {
            break;
        }
        if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY ||
            DWC_MATCH->matchType == DWC_MATCH_FRIENDS) {
            if (DwcMatch_RestartOrFail(profileId) == 0) {
                return 0;
            }
        } else if (DWC_MATCH->matchType == DWC_MATCH_JOIN) {
            DWC_MATCH->subjectProfileId = profileId;
            DwcMatch_CloseAllPeers();
            DwcMatch_CancelOrRestartMatch(0);
        }
        break;
    case DWC_CMD_DROP_PEER:
    case DWC_CMD_DROP_PEER_ACK:
    case DWC_CMD_DROP_PEER_END:
        if (DwcMatch_HandleConnectedCommands(profileId, command, data[0]) == 0) {
            return 0;
        }
        break;
    case DWC_CMD_CLOSE_PEERS:
        if (profileId != DWC_MATCH->profileIds[0]) {
            return 1;
        }
        for (i = 0; i < count; i++) {
            peerPlayerId = DwcMatch_FindPlayerId(data[i], 0);
            if (peerPlayerId != 0xff) {
                Dwc_ClosePlayerConnection(peerPlayerId);
            }
        }
        break;
    case DWC_CMD_POLL_TIMEOUT:
        timeout = gDwcMatchTimer;
        if (timeout != 0 && timeout->isEnabled != 0 &&
            DWC_TICKS_TO_MSEC(OS_GetTick() - timeout->startTick) >= timeout->timeout) {
            values[0] = 1;
        } else {
            values[0] = 0;
        }
        if (DwcMatch_CheckCommandResult(DwcMatch_SendMatchCommand(
                DWC_CMD_TIMEOUT_REPLY, profileId, address, port, values, 1))) {
            return 0;
        }
        break;
    case DWC_CMD_TIMEOUT_REPLY:
        if (DWC_MATCH->state != DWC_STATE_POLL_TIMEOUT) {
            break;
        }
        peerPlayerId = DwcMatch_FindPlayerId(profileId, 0);
        if (peerPlayerId == 0xff) {
            break;
        }
        timeout = gDwcMatchTimer;
        playerBit = 1 << peerPlayerId;
        timeout->repliedMask |= 1 << peerPlayerId;
        if (data[0] != 0) {
            gDwcMatchTimer->expiredMask |= playerBit;
        }
        break;
    case DWC_CMD_HOST_DONE:
        DwcMatch_Fail(12, 0);
        return 0;
    case DWC_CMD_FRIEND_CHECK:
        if (DWC_MATCH->matchType != DWC_MATCH_FRIENDS || DWC_MATCH->relaxFriendChecks != 0) {
            break;
        }
        for (i = 1; i <= DWC_MATCH->peerCount; i++) {
            if (profileId != DWC_MATCH->profileIds[i]) {
                continue;
            }
            if (data[0] == 0) {
                if (DWC_MATCH->state == DWC_STATE_ACCEPT_NAT ||
                    DWC_MATCH->state == DWC_STATE_ACCEPT_CONNECT) {
                    if (DwcMatch_CheckCommandResult(DwcMatch_CancelPendingPlayer())) {
                        return 0;
                    }
                }
                if (DWC_MATCH->nat.cookie != 0) {
                    GsNat_CancelNegotiation(DWC_MATCH->nat.cookie);
                    DWC_MATCH->nat.cookie = 0;
                }
                DwcMatch_RestartPeerMatch();
            } else {
                work = DWC_MATCH;
                peerPlayerId = DwcMatch_FindPlayerId(profileId, 0);
                work->friendMask |= 1 << peerPlayerId;
            }
            break;
        }
        break;
    case DWC_CMD_PONG:
        break;
    case DWC_CMD_PING:
        for (i = 1; i <= DWC_MATCH->peerCount; i++) {
            if (profileId == DWC_MATCH->profileIds[i]) {
                if (DwcMatch_CheckCommandResult(DwcMatch_SendMatchCommand(
                        DWC_CMD_PONG, profileId, address, port, 0, 0))) {
                    return 0;
                }
                break;
            }
        }
        break;
    }
    return 1;
}

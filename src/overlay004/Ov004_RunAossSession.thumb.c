#pragma thumb on
#include "ov004_aoss.h"

static inline int Fail(AossParams *params, int result) {
    params->result = result;
    Ov004_FreeAossScans();
    return -1;
}

/* Looks for the access point, joins its network and opens the socket. Then request and answer by
 * turns: in state 0, 1 and 2 it sends request 1, 2 and 3, and 100 is the end. What fails is tried
 * again, scanCount and retryCount times.
 *
 * Scan, join and socket come twice more: state 1 rejoins once with the next address if needed, and
 * on the transition to state 2 the client rejoins using the same address. */
int Ov004_RunAossSession(AossParams *params) {
    AossAttempts scan = gOv004_AossScanAttempts;
    AossAttempts retry = {0, 0};
    int enable = 1;
    int failures = 0;
    SocketAddress from;
    int fromLength;
    PollFd poll;
    AossTimeval timeval;
    SocketAddress local;
    AossId ids[3];
    AossJoin join;
    AossPeer peer;
    s16 timeout;
    int state = 0;
    int next;
    u32 address = 0;
    AossPacket *packet;
    int length;
    int found;
    int result;
    s16 i;

    Ov004_AossMemset(ids, 0, sizeof(ids));
    scan.count = params->scanCount;
    if (scan.count == -1) {
        scan.count = 10;
    }
    retry.count = params->retryCount;
    if (retry.count == -1) {
        retry.count = 10;
    }
    scan.interval = params->scanInterval;
    if (scan.interval == -1) {
        scan.interval = 100;
    }
    retry.interval = params->retryInterval;
    if (retry.interval == -1) {
        retry.interval = 100;
    }
    timeout = params->timeout;
    if (timeout == -1) {
        timeout = 2000;
    }

    Ov004_StartAossSession(params);
    if ((gOv004_AossSession.wanted & 1) != 1) {
        Ov004_SetAossError(19);
        return Fail(params, AOSS_RESULT_FAILED);
    }
    i = 0;
    Ov004_ReportAossStep(0);
    for (;; i++) {
        if (gOv004_AossScans != 0) {
            Ov004_AossFree(gOv004_AossScans);
            gOv004_AossScans = 0;
        }
        if (Ov004_ScanForAoss(&gOv004_AossScans) == -1) {
            return Fail(params, AOSS_RESULT_FAILED);
        }
        found = Ov004_CheckAossScan(gOv004_AossScans);
        if (found == AOSS_SCAN_SEVERAL) {
            return Fail(params, AOSS_RESULT_SEVERAL_FOUND);
        }
        if (found == AOSS_SCAN_ONE) {
            break;
        }
        if (i >= scan.count) {
            return Fail(params, AOSS_RESULT_NOT_FOUND);
        }
        Ov004_AossSleep(scan.interval);
    }
    Ov004_ReportAossStep(1);
    Ov004_AossMemset(&join, 0, sizeof(join));
    if (Ov004_FillAossJoin(&join) != 0) {
        return Fail(params, AOSS_RESULT_FAILED);
    }
    gOv004_AossJoined = Ov004_AossMalloc(sizeof(AossScanList));
    if (gOv004_AossJoined == 0) {
        return Fail(params, AOSS_RESULT_FAILED);
    }
    Ov004_AossMemset(gOv004_AossJoined, 0, sizeof(AossScanList));
    for (i = 0; i < scan.count; i++) {
        result = Ov004_JoinAossNetwork(&join, gOv004_AossJoined);
        if (result == -1) {
            return Fail(params, AOSS_RESULT_FAILED);
        }
        if (result != 0 || (result == 0 && gOv004_AossJoined->count != 1)) {
            Ov004_AossSleep(scan.interval);
        } else {
            break;
        }
    }
    if (i == scan.count) {
        return Fail(params, AOSS_RESULT_FAILED);
    }
    if (Ov004_StartAossSockets(AOSS_OWN_ADDRESS, 0xffffff00, AOSS_OWN_ADDRESS) != 0) {
        Ov004_SetAossError(12);
        return Fail(params, AOSS_RESULT_FAILED);
    }
    Ov004_FreeAossScans();
    Ov004_MakeAossIds(3, ids, params->mac);
    gOv004_AossSocket = Ov004_AossOpenSocket(2, 2, 0);
    if (gOv004_AossSocket < 0) {
        return Fail(params, AOSS_RESULT_FAILED);
    }
    if (Ov004_IgnoreAossSocketOption(gOv004_AossSocket, 0xffff, 1, &enable, 4) < 0) {
        Ov004_SetAossError(11);
        return Fail(params, AOSS_RESULT_FAILED);
    }
    Ov004_AossMemset(&local, 0, sizeof(local));
    local.family = 2;
    local.address = Ov004_AossHtonl(AOSS_OWN_ADDRESS);
    local.port = Ov004_AossHtons(AOSS_PORT);
    if (Ov004_AossBind(gOv004_AossSocket, &local, 8) < 0) {
        return Fail(params, AOSS_RESULT_FAILED);
    }

    for (;;) {
        packet = gOv004_AossPacket;
        Ov004_AossMemset(&peer, 0, sizeof(peer));
        peer.ownAddress = AOSS_OWN_ADDRESS;
        peer.address = AOSS_PEER_ADDRESS;
        for (;;) {
            if (state == 1 && gOv004_AossSession.joined != 1) {
                if (gOv004_AossSocket != -1) {
                    Ov004_AossCloseSocket(gOv004_AossSocket);
                }
                gOv004_AossSocket = -1;
                if (Ov004_StopAossSockets() != 0) {
                    return Fail(params, AOSS_RESULT_FAILED);
                }
                gOv004_AossScans = Ov004_AossMalloc(sizeof(AossScanList));
                if (gOv004_AossScans == 0) {
                    return Fail(params, AOSS_RESULT_FAILED);
                }
                for (;; i++) {
                    if (gOv004_AossScans != 0) {
                        Ov004_AossFree(gOv004_AossScans);
                        gOv004_AossScans = 0;
                    }
                    result = Ov004_ScanForAoss(&gOv004_AossScans);
                    if (result == -1) {
                        return Fail(params, AOSS_RESULT_FAILED);
                    }
                    found = Ov004_CheckAossScan(gOv004_AossScans);
                    if (found == AOSS_SCAN_SEVERAL) {
                        return Fail(params, AOSS_RESULT_SEVERAL_FOUND);
                    }
                    if (found == AOSS_SCAN_ONE) {
                        break;
                    }
                    if (i >= scan.count) {
                        return Fail(params, AOSS_RESULT_NOT_FOUND);
                    }
                    Ov004_AossSleep(scan.interval);
                }
                if (result == -1) {
                    return Fail(params, AOSS_RESULT_FAILED);
                }
                gOv004_AossJoined = Ov004_AossMalloc(sizeof(AossScanList));
                if (gOv004_AossJoined == 0) {
                    return Fail(params, AOSS_RESULT_FAILED);
                }
                Ov004_AossMemset(gOv004_AossJoined, 0, sizeof(AossScanList));
                for (i = 0; i < scan.count; i++) {
                    result = Ov004_JoinAossNetwork(&join, gOv004_AossJoined);
                    if (result == -1) {
                        return Fail(params, AOSS_RESULT_FAILED);
                    }
                    if (result != 0 || (result == 0 && gOv004_AossJoined->count != 1)) {
                        Ov004_AossSleep(scan.interval);
                    } else {
                        break;
                    }
                }
                if (i == scan.count) {
                    return Fail(params, AOSS_RESULT_FAILED);
                }
                address = Ov004_GetNextAossAddress(gOv004_AossSession.address,
                                                   gOv004_AossSession.netmask);
                if (Ov004_StartAossSockets(address, gOv004_AossSession.netmask, address) != 0) {
                    Ov004_SetAossError(12);
                    return Fail(params, AOSS_RESULT_FAILED);
                }
                gOv004_AossSession.joined = 1;
                Ov004_FreeAossScans();
                gOv004_AossSocket = Ov004_AossOpenSocket(2, 2, 0);
                if (gOv004_AossSocket < 0) {
                    return Fail(params, AOSS_RESULT_FAILED);
                }
                if (Ov004_IgnoreAossSocketOption(gOv004_AossSocket, 0xffff, 1, &enable, 4) < 0) {
                    Ov004_SetAossError(11);
                    return Fail(params, AOSS_RESULT_FAILED);
                }
                Ov004_AossMemset(&local, 0, sizeof(local));
                local.family = 2;
                local.address = Ov004_AossHtonl(address);
                local.port = Ov004_AossHtons(AOSS_PORT);
                if (Ov004_AossBind(gOv004_AossSocket, &local, 8) < 0) {
                    return Fail(params, AOSS_RESULT_FAILED);
                }
            }
            if (Ov004_SendAossRequest(state, &peer, ids, gOv004_AossSocket) == -1) {
                Ov004_SetAossError(state + 0x1000);
                return Fail(params, AOSS_RESULT_FAILED);
            }
            Ov004_AossMemset(packet, 0, sizeof(AossPacket));
            Ov004_ClearAossPoll(&poll);
            Ov004_SetAossReadPoll(gOv004_AossSocket, &poll);
            timeval.seconds = timeout / 1000;
            timeval.microseconds = timeout % 1000 * 1000;
            if (Ov004_PollAossReadSocket(gOv004_AossSocket + 1, &poll, 0, 0, &timeval) > 0) {
                break;
            }
            failures++;
            if (failures > retry.count) {
                if (state == 0) {
                    Ov004_SetAossError(AOSS_ERROR_NO_ANSWER_1);
                } else if (state == 1) {
                    Ov004_SetAossError(AOSS_ERROR_NO_ANSWER_2);
                } else {
                    Ov004_SetAossError(AOSS_ERROR_NO_ANSWER_3);
                }
                result = -1;
                goto closeSocket;       /* out of both loops */
            }
            Ov004_AossSleep(retry.interval);
        }
        fromLength = 8;
        length = Ov004_AossReceiveFrom(gOv004_AossSocket, packet->data, 1500, 0, &from,
                                       &fromLength);
        packet->socket = gOv004_AossSocket;
        packet->length = Ov004_AossNtohs(length);
        next = Ov004_HandleAossPacket(state, packet, &failures, ids, gOv004_AossSocket);
        if (next == 100) {
            result = 0;
            break;
        }
        if (next == -1) {
            result = -1;
            break;
        }
        if (state != next) {
            if (next == 2) {
                if (gOv004_AossSocket != -1) {
                    Ov004_AossCloseSocket(gOv004_AossSocket);
                }
                gOv004_AossSocket = -1;
                if (Ov004_StopAossSockets() != 0) {
                    return Fail(params, AOSS_RESULT_FAILED);
                }
                i = 0;
                Ov004_ReportAossStep(4);
                for (;; i++) {
                    if (gOv004_AossScans != 0) {
                        Ov004_AossFree(gOv004_AossScans);
                        gOv004_AossScans = 0;
                    }
                    if (Ov004_ScanForAoss(&gOv004_AossScans) == -1) {
                        return Fail(params, AOSS_RESULT_FAILED);
                    }
                    found = Ov004_CheckAossScan(gOv004_AossScans);
                    if (found == AOSS_SCAN_SEVERAL) {
                        return Fail(params, AOSS_RESULT_SEVERAL_FOUND);
                    }
                    if (found == AOSS_SCAN_ONE) {
                        break;
                    }
                    if (i >= scan.count) {
                        return Fail(params, AOSS_RESULT_NOT_FOUND);
                    }
                    Ov004_AossSleep(scan.interval);
                }
                gOv004_AossJoined = Ov004_AossMalloc(sizeof(AossScanList));
                if (gOv004_AossJoined == 0) {
                    return Fail(params, AOSS_RESULT_FAILED);
                }
                Ov004_AossMemset(gOv004_AossJoined, 0, sizeof(AossScanList));
                for (i = 0; i < scan.count; i++) {
                    result = Ov004_JoinAossNetwork(&join, gOv004_AossJoined);
                    if (result == -1) {
                        return Fail(params, AOSS_RESULT_FAILED);
                    }
                    if (result != 0 || (result == 0 && gOv004_AossJoined->count != 1)) {
                        Ov004_AossSleep(scan.interval);
                    } else {
                        break;
                    }
                }
                if (i == scan.count) {
                    return Fail(params, AOSS_RESULT_FAILED);
                }
                if (Ov004_StartAossSockets(address, gOv004_AossSession.netmask, address) != 0) {
                    Ov004_SetAossError(12);
                    return Fail(params, AOSS_RESULT_FAILED);
                }
                Ov004_FreeAossScans();
                gOv004_AossSocket = Ov004_AossOpenSocket(2, 2, 0);
                if (gOv004_AossSocket < 0) {
                    return Fail(params, AOSS_RESULT_FAILED);
                }
                if (Ov004_IgnoreAossSocketOption(gOv004_AossSocket, 0xffff, 1, &enable, 4) < 0) {
                    Ov004_SetAossError(11);
                    return Fail(params, AOSS_RESULT_FAILED);
                }
                Ov004_AossMemset(&local, 0, sizeof(local));
                local.family = 2;
                local.address = Ov004_AossHtonl(address);
                local.port = Ov004_AossHtons(AOSS_PORT);
                if (Ov004_AossBind(gOv004_AossSocket, &local, 8) < 0) {
                    return Fail(params, AOSS_RESULT_FAILED);
                }
            }
            state = next;
            continue;
        }
        state = next;
        if (failures > retry.count) {
            if (next == 0) {
                Ov004_SetAossError(AOSS_ERROR_NO_ANSWER_1);
            } else if (next == 1) {
                Ov004_SetAossError(AOSS_ERROR_NO_ANSWER_2);
            } else {
                Ov004_SetAossError(AOSS_ERROR_NO_ANSWER_3);
            }
            result = -1;
            break;
        }
        Ov004_AossSleep(retry.interval);
    }

closeSocket:
    if (gOv004_AossSocket != -1) {
        Ov004_AossCloseSocket(gOv004_AossSocket);
    }
    gOv004_AossSocket = -1;
    if (Ov004_StopAossSockets() != 0) {
        return Fail(params, AOSS_RESULT_FAILED);
    }
    if (result != 0) {
        switch (Ov004_GetAossError()) {
        case AOSS_ERROR_NO_ANSWER_1:
            result = AOSS_RESULT_NO_ANSWER_1;
            break;
        case AOSS_ERROR_NO_ANSWER_2:
            result = AOSS_RESULT_NO_ANSWER_2;
            break;
        case AOSS_ERROR_NO_ANSWER_3:
            result = AOSS_RESULT_NO_ANSWER_3;
            break;
        case AOSS_ERROR_REFUSED_2:
            result = AOSS_RESULT_REFUSED_2;
            break;
        case AOSS_ERROR_REFUSED_3:
            result = AOSS_RESULT_REFUSED_3;
            break;
        default:
            result = AOSS_RESULT_FAILED;
            break;
        }
        return Fail(params, result);
    }
    if (Ov004_StoreAossSettings(params) != 0) {
        return Fail(params, AOSS_RESULT_NOT_STORED);
    }
    return 0;
}

#pragma thumb on
#include "ov004_aoss.h"

static inline int Fail(AossParams *params, int result) {
    params->result = result;
    Ov004_FreeAossScans();
    return -1;
}

/* State 1 rejoins once with the next address if needed. On the transition
 * to state 2 the client rejoins using the same address. */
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
        return Fail(params, 15);
    }
    i = 0;
    Ov004_ReportAossStep(0);
    for (;; i++) {
        if (gOv004_AossScans != 0) {
            Ov004_AossFree(gOv004_AossScans);
            gOv004_AossScans = 0;
        }
        if (Ov004_ScanForAoss(&gOv004_AossScans) == -1) {
            return Fail(params, 15);
        }
        found = Ov004_CheckAossScan(gOv004_AossScans);
        if (found == 4) {
            return Fail(params, 2);
        }
        if (found == 0) {
            break;
        }
        if (i >= scan.count) {
            return Fail(params, 1);
        }
        Ov004_AossSleep(scan.interval);
    }
    Ov004_ReportAossStep(1);
    Ov004_AossMemset(&join, 0, sizeof(join));
    if (Ov004_FillAossJoin(&join) != 0) {
        return Fail(params, 15);
    }
    gOv004_AossJoined = Ov004_AossMalloc(sizeof(AossScanList));
    if (gOv004_AossJoined == 0) {
        return Fail(params, 15);
    }
    Ov004_AossMemset(gOv004_AossJoined, 0, sizeof(AossScanList));
    for (i = 0; i < scan.count; i++) {
        result = Ov004_JoinAossNetwork(&join, gOv004_AossJoined);
        if (result == -1) {
            return Fail(params, 15);
        }
        if (result != 0 || (result == 0 && gOv004_AossJoined->count != 1)) {
            Ov004_AossSleep(scan.interval);
        } else {
            break;
        }
    }
    if (i == scan.count) {
        return Fail(params, 15);
    }
    if (Ov004_StartAossSockets(0xc0a80b65, 0xffffff00, 0xc0a80b65) != 0) {
        Ov004_SetAossError(12);
        return Fail(params, 15);
    }
    Ov004_FreeAossScans();
    Ov004_MakeAossIds(3, ids, params->mac);
    gOv004_AossSocket = Ov004_AossOpenSocket(2, 2, 0);
    if (gOv004_AossSocket < 0) {
        return Fail(params, 15);
    }
    if (Ov004_IgnoreAossSocketOption(gOv004_AossSocket, 0xffff, 1, &enable, 4) < 0) {
        Ov004_SetAossError(11);
        return Fail(params, 15);
    }
    Ov004_AossMemset(&local, 0, sizeof(local));
    local.family = 2;
    local.address = Ov004_AossHtonl(0xc0a80b65);
    local.port = Ov004_AossHtons(0x5790);
    if (Ov004_AossBind(gOv004_AossSocket, &local, 8) < 0) {
        return Fail(params, 15);
    }

    for (;;) {
        packet = gOv004_AossPacket;
        Ov004_AossMemset(&peer, 0, sizeof(peer));
        peer.ownAddress = 0xc0a80b65;
        peer.address = 0xc0a80b01;
        for (;;) {
            if (state == 1 && gOv004_AossSession.joined != 1) {
                if (gOv004_AossSocket != -1) {
                    Ov004_AossCloseSocket(gOv004_AossSocket);
                }
                gOv004_AossSocket = -1;
                if (Ov004_StopAossSockets() != 0) {
                    return Fail(params, 15);
                }
                gOv004_AossScans = Ov004_AossMalloc(sizeof(AossScanList));
                if (gOv004_AossScans == 0) {
                    return Fail(params, 15);
                }
                for (;; i++) {
                    if (gOv004_AossScans != 0) {
                        Ov004_AossFree(gOv004_AossScans);
                        gOv004_AossScans = 0;
                    }
                    result = Ov004_ScanForAoss(&gOv004_AossScans);
                    if (result == -1) {
                        return Fail(params, 15);
                    }
                    found = Ov004_CheckAossScan(gOv004_AossScans);
                    if (found == 4) {
                        return Fail(params, 2);
                    }
                    if (found == 0) {
                        break;
                    }
                    if (i >= scan.count) {
                        return Fail(params, 1);
                    }
                    Ov004_AossSleep(scan.interval);
                }
                if (result == -1) {
                    return Fail(params, 15);
                }
                gOv004_AossJoined = Ov004_AossMalloc(sizeof(AossScanList));
                if (gOv004_AossJoined == 0) {
                    return Fail(params, 15);
                }
                Ov004_AossMemset(gOv004_AossJoined, 0, sizeof(AossScanList));
                for (i = 0; i < scan.count; i++) {
                    result = Ov004_JoinAossNetwork(&join, gOv004_AossJoined);
                    if (result == -1) {
                        return Fail(params, 15);
                    }
                    if (result != 0 || (result == 0 && gOv004_AossJoined->count != 1)) {
                        Ov004_AossSleep(scan.interval);
                    } else {
                        break;
                    }
                }
                if (i == scan.count) {
                    return Fail(params, 15);
                }
                address = Ov004_GetNextAossAddress(gOv004_AossSession.address,
                                                   gOv004_AossSession.netmask);
                if (Ov004_StartAossSockets(address, gOv004_AossSession.netmask, address) != 0) {
                    Ov004_SetAossError(12);
                    return Fail(params, 15);
                }
                gOv004_AossSession.joined = 1;
                Ov004_FreeAossScans();
                gOv004_AossSocket = Ov004_AossOpenSocket(2, 2, 0);
                if (gOv004_AossSocket < 0) {
                    return Fail(params, 15);
                }
                if (Ov004_IgnoreAossSocketOption(gOv004_AossSocket, 0xffff, 1, &enable, 4) < 0) {
                    Ov004_SetAossError(11);
                    return Fail(params, 15);
                }
                Ov004_AossMemset(&local, 0, sizeof(local));
                local.family = 2;
                local.address = Ov004_AossHtonl(address);
                local.port = Ov004_AossHtons(0x5790);
                if (Ov004_AossBind(gOv004_AossSocket, &local, 8) < 0) {
                    return Fail(params, 15);
                }
            }
            if (Ov004_SendAossRequest(state, &peer, ids, gOv004_AossSocket) == -1) {
                Ov004_SetAossError(state + 0x1000);
                return Fail(params, 15);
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
                    Ov004_SetAossError(15);
                } else if (state == 1) {
                    Ov004_SetAossError(16);
                } else {
                    Ov004_SetAossError(17);
                }
                result = -1;
                goto done;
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
                    return Fail(params, 15);
                }
                i = 0;
                Ov004_ReportAossStep(4);
                for (;; i++) {
                    if (gOv004_AossScans != 0) {
                        Ov004_AossFree(gOv004_AossScans);
                        gOv004_AossScans = 0;
                    }
                    if (Ov004_ScanForAoss(&gOv004_AossScans) == -1) {
                        return Fail(params, 15);
                    }
                    found = Ov004_CheckAossScan(gOv004_AossScans);
                    if (found == 4) {
                        return Fail(params, 2);
                    }
                    if (found == 0) {
                        break;
                    }
                    if (i >= scan.count) {
                        return Fail(params, 1);
                    }
                    Ov004_AossSleep(scan.interval);
                }
                gOv004_AossJoined = Ov004_AossMalloc(sizeof(AossScanList));
                if (gOv004_AossJoined == 0) {
                    return Fail(params, 15);
                }
                Ov004_AossMemset(gOv004_AossJoined, 0, sizeof(AossScanList));
                for (i = 0; i < scan.count; i++) {
                    result = Ov004_JoinAossNetwork(&join, gOv004_AossJoined);
                    if (result == -1) {
                        return Fail(params, 15);
                    }
                    if (result != 0 || (result == 0 && gOv004_AossJoined->count != 1)) {
                        Ov004_AossSleep(scan.interval);
                    } else {
                        break;
                    }
                }
                if (i == scan.count) {
                    return Fail(params, 15);
                }
                if (Ov004_StartAossSockets(address, gOv004_AossSession.netmask, address) != 0) {
                    Ov004_SetAossError(12);
                    return Fail(params, 15);
                }
                Ov004_FreeAossScans();
                gOv004_AossSocket = Ov004_AossOpenSocket(2, 2, 0);
                if (gOv004_AossSocket < 0) {
                    return Fail(params, 15);
                }
                if (Ov004_IgnoreAossSocketOption(gOv004_AossSocket, 0xffff, 1, &enable, 4) < 0) {
                    Ov004_SetAossError(11);
                    return Fail(params, 15);
                }
                Ov004_AossMemset(&local, 0, sizeof(local));
                local.family = 2;
                local.address = Ov004_AossHtonl(address);
                local.port = Ov004_AossHtons(0x5790);
                if (Ov004_AossBind(gOv004_AossSocket, &local, 8) < 0) {
                    return Fail(params, 15);
                }
            }
            state = next;
            continue;
        }
        state = next;
        if (failures > retry.count) {
            if (next == 0) {
                Ov004_SetAossError(15);
            } else if (next == 1) {
                Ov004_SetAossError(16);
            } else {
                Ov004_SetAossError(17);
            }
            result = -1;
            break;
        }
        Ov004_AossSleep(retry.interval);
    }

done:
    if (gOv004_AossSocket != -1) {
        Ov004_AossCloseSocket(gOv004_AossSocket);
    }
    gOv004_AossSocket = -1;
    if (Ov004_StopAossSockets() != 0) {
        return Fail(params, 15);
    }
    if (result != 0) {
        switch (Ov004_GetAossError()) {
        case 15:
            result = 3;
            break;
        case 16:
            result = 4;
            break;
        case 17:
            result = 5;
            break;
        case 20:
            result = 7;
            break;
        case 21:
            result = 8;
            break;
        default:
            result = 15;
            break;
        }
        return Fail(params, result);
    }
    if (Ov004_StoreAossSettings(params) != 0) {
        return Fail(params, 6);
    }
    return 0;
}

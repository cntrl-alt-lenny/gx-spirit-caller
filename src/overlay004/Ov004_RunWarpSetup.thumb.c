#pragma thumb on
#include "ov004_warp.h"

#define PACKET_SIZE 0x800

/* Find the access point, join and exchange messages in half-second steps. Return WARP_OK, the
 * error, or 0 if the join returns 0. */
int Ov004_RunWarpSetup(void) {
    int socket = 0;
    int result = -5;
    u32 sentAt = 0;
    int tries = 0;
    int done = 0;
    WarpSockaddr local;
    WarpSockaddr from;
    int type;
    int length;
    u32 now;
    u8 *value;

    gOv004_WarpExchangeStep = 1;
    while (!done && gOv004_WarpStopping == 0) {
        OS_Sleep(500);
        switch (gOv004_WarpExchangeStep) {
        case 1:         /* find the access point */
            result = Ov004_FindWarpAccessPoint();
            if (result != WARP_OK) {
                done = 1;
                break;
            }
            gOv004_WarpStep = WARP_STEP_FOUND;
            Ov004_ReportWarpStatus();
            gOv004_WarpExchangeStep = 2;
            break;
        case 2:         /* join its network */
            result = Ov004_JoinWarpNetwork();
            if (result != WARP_OK) {
                done = 1;
                break;
            }
            gOv004_WarpExchangeStep = 3;
            break;
        case 3:         /* open the socket */
            socket = SOC_OpenSocket(2, 2, 0);
            if (socket < 0) {
                result = WARP_NO_NETWORK;
                done = 1;
                break;
            }
            __builtin__clear(&local, sizeof(local));
            local.length = sizeof(local);
            local.family = 2;
            local.port = WARP_SWAP16(WARP_PORT);
            local.address = 0;
            result = SOC_BindSocket(socket, &local);
            if (result < 0) {
                result = WARP_NO_NETWORK;
                done = 1;
                break;
            }
            gOv004_WarpExchangeStep = 4;
            break;
        case 4:         /* wait for the first message */
            if (Ov004_GetWarpTime() >= gOv004_WarpDeadline) {
                SOC_CloseSocket(socket);
                result = WARP_NOT_FOUND;
                done = 1;
                break;
            }
            from.length = sizeof(from);
            Ov004_MakeWarpFirstKey(&gOv004_WarpFirstKey, &from);
            if (SOC_RecvFrom(socket, &gOv004_WarpPacket, PACKET_SIZE, 4, &from) <= 0) {
                break;
            }
            if (Ov004_CheckWarpFirstMessage(&gOv004_WarpPacket, &gOv004_WarpWantsMac) == 0) {
                break;
            }
            gOv004_WarpDeadline = Ov004_GetWarpTime() + 30000;
            gOv004_WarpExchangeStep = 5;
            gOv004_WarpStep = WARP_STEP_ANSWERED;
            Ov004_ReportWarpStatus();
            break;
        case 5:         /* answer it */
            gOv004_WarpSentSize = Ov004_MakeWarpFirstAnswer(&gOv004_WarpPacket);
            Ov004_SendWarpPacket(socket, &from, &gOv004_WarpPacket, gOv004_WarpSentSize);
            sentAt = Ov004_GetWarpTime();
            gOv004_WarpExchangeStep = 6;
            break;
        case 6:         /* wait for the access point's half of the key */
            if (Ov004_GetWarpTime() >= gOv004_WarpDeadline) {
                SOC_CloseSocket(socket);
                result = WARP_NO_KEY;
                done = 1;
                break;
            }
            if (SOC_RecvFrom(socket, &gOv004_WarpPacket, PACKET_SIZE, 4, &from) > 0 &&
                Ov004_ReadWarpPacket(&gOv004_WarpPacket, WARP_PACKET_PEER_KEY,
                                     (u8 *)&gOv004_WarpMessage,
                                     (u8 *)&gOv004_WarpFirstKey) != 0) {
                value = Ov004_GetFirstWarpItem(&gOv004_WarpMessage, &type, &length);
                if (type != WARP_ITEM_PEER_KEY) {
                    break;
                }
                now = Ov004_GetWarpTime();
                __memcpy(gOv004_WarpSessionKey, value, 8);
                Ov004_GetMd5(gOv004_WarpDigest, &now, sizeof(now));
                tries = 0;
                gOv004_WarpExchangeStep = 7;
                gOv004_WarpStep = WARP_STEP_HAS_KEY;
                gOv004_WarpDeadline = -1;
                Ov004_ReportWarpStatus();
                break;
            }
            if (Ov004_GetWarpTime() >= sentAt + 1000) {
                gOv004_WarpExchangeStep = 5;
            }
            break;
        case 7:         /* send our half */
            gOv004_WarpMessageSize = Ov004_MakeWarpMessage(&gOv004_WarpMessage, WARP_ITEM_OWN_KEY,
                                                           gOv004_WarpDigest, 8);
            gOv004_WarpSentSize = Ov004_MakeWarpPacket(&gOv004_WarpPacket, WARP_PACKET_OWN_KEY,
                                                       &gOv004_WarpMessage, gOv004_WarpMessageSize,
                                                       (u8 *)&gOv004_WarpFirstKey);
            Ov004_SendWarpPacket(socket, &from, &gOv004_WarpPacket, gOv004_WarpSentSize);
            sentAt = Ov004_GetWarpTime();
            __builtin__clear(&gOv004_WarpReceived, sizeof(gOv004_WarpReceived));
            gOv004_WarpExchangeStep = 8;
            break;
        case 8:         /* wait for the settings */
            if (SOC_RecvFrom(socket, &gOv004_WarpPacket, PACKET_SIZE, 4, &from) > 0
                && (gOv004_WarpMessageSize = Ov004_ReadWarpPacket(&gOv004_WarpPacket,
                                                               WARP_PACKET_SETTINGS,
                                                               (u8 *)&gOv004_WarpMessage,
                                                               gOv004_WarpSessionKey)) != 0
                && Ov004_ReadWarpSettings(&gOv004_WarpMessage) != 0) {
                if (gOv004_WarpReceived.settings.name[0] != 0) {
                    gOv004_WarpHasName = 1;
                } else {
                    gOv004_WarpHasName = 0;
                }
                tries = 0;
                gOv004_WarpExchangeStep = 9;
                break;
            }
            if (Ov004_GetWarpTime() >= sentAt + 1000) {
                tries++;
                if (tries >= 10) {
                    SOC_CloseSocket(socket);
                    result = WARP_NO_NETWORK;
                    done = 1;
                    break;
                }
                gOv004_WarpExchangeStep = 7;
            }
            break;
        case 9:         /* confirm them */
            gOv004_WarpMessageSize = Ov004_MakeWarpMessage(&gOv004_WarpMessage, WARP_ITEM_HAS_NAME,
                                                           &gOv004_WarpHasName, 1);
            gOv004_WarpSentSize = Ov004_MakeWarpPacket(&gOv004_WarpPacket, WARP_PACKET_CONFIRM,
                                                       &gOv004_WarpMessage, gOv004_WarpMessageSize,
                                                       gOv004_WarpSessionKey);
            if (Ov004_GetWarpDriverState() != DRIVER_JOINED) {
                sentAt = Ov004_GetWarpTime() + 1000;
                tries = 10;
                gOv004_WarpExchangeStep = 10;
                break;
            }
            Ov004_SendWarpPacket(socket, &from, &gOv004_WarpPacket, gOv004_WarpSentSize);
            sentAt = Ov004_GetWarpTime();
            gOv004_WarpExchangeStep = 10;
            break;
        case 10:        /* confirm again until all tries are used, then hand the settings out */
            if (Ov004_GetWarpTime() >= sentAt + 1000) {
                tries++;
                if (tries >= 10) {
                    done = 1;
                    result = Ov004_ConvertWarpSettings();
                    break;
                }
                gOv004_WarpExchangeStep = 9;
            }
            break;
        }
    }
    if (socket != 0) {
        SOC_CloseSocket(socket);
    }
    if (gOv004_WarpStopping != 0) {
        result = WARP_STOPPED;
    }
    return result;
}

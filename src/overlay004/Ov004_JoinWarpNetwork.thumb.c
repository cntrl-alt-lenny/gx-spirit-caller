#pragma thumb on
#include "ov004_warp.h"

/* Joins the network found and starts the sockets. Returns 1 on success or a negative error. The
 * null-description guard returns 0. */
int Ov004_JoinWarpNetwork(void) {
    int running = 1;
    int result = WARP_NO_NETWORK;
    int message;
    ClientTimer alarm;
    ClientNetwork *desc = &gOv004_WarpScans[gOv004_WarpNetworkIndex];

    if (desc == 0) {
        return 0;
    }
    if (Ov004_JoinWarpWcm(desc, 0, 0x30000) == 0) {
        return WARP_NO_NETWORK;
    }
    OS_CreateAlarm(&alarm);
    OS_SetAlarm(&alarm, MS_TO_TICKS(8000), Ov004_PostWarpAlarm, (void *)DRIVER_MESSAGE_JOIN_ALARM);
    do {
        if (Ov004_GetWarpTime() >= gOv004_WarpDeadline) {
            result = WARP_NOT_FOUND;
            break;
        }
        if (gOv004_WarpStopping != 0) {
            result = WARP_STOPPED;
            break;
        }
        OS_Sleep(10);
        while ((message = Ov004_TakeWarpMessage()) != 0) {
            switch (message) {
            case DRIVER_MESSAGE_SCAN_ROUND:
            case DRIVER_MESSAGE_FOUND:
            case DRIVER_MESSAGE_JOIN_ALARM:
            case DRIVER_MESSAGE_SCAN_ALARM:
                break;
            case DRIVER_MESSAGE_JOINED:
                running = 0;
                result = WARP_OK;
                break;
            case DRIVER_MESSAGE_JOIN_FAILED:
                if (gOv004_WarpStopping != 0) {
                    running = 0;
                    result = WARP_STOPPED;
                } else if (Ov004_JoinWarpWcm(desc, 0, 0x30000) == 0) {
                    return result;
                }
                break;
            default:
                running = 0;
                break;
            }
        }
    } while (running);
    Os_CancelAlarm(&alarm);
    while (Ov004_TakeWarpMessage() != 0) {
    }
    if (result > 0) {
        gOv004_WarpHasJoined = 1;
        if (SOC_Startup(&gOv004_WarpSocketConfig) < 0) {
            result = WARP_NO_NETWORK;
        } else {
            gOv004_WarpSocketsRunning = 1;
        }
    }
    return result;
}

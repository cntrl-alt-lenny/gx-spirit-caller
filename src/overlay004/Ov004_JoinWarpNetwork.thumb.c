#pragma thumb on
#include "ov004_warp.h"

/* Joins the network found and starts the sockets. Returns 1 on success or a negative error. The
 * null-description guard returns 0. */
int Ov004_JoinWarpNetwork(void) {
    int running = 1;
    int result = -2;
    int message;
    ClientTimer alarm;
    ClientNetwork *desc = &gOv004_WarpScans[gOv004_WarpNetworkIndex];

    if (desc == 0) {
        return 0;
    }
    if (Ov004_JoinWarpWcm(desc, 0, 0x30000) == 0) {
        return -2;
    }
    OS_CreateAlarm(&alarm);
    OS_SetAlarm(&alarm, MS_TO_TICKS(8000), Ov004_PostWarpAlarm, (void *)18);
    do {
        if (Ov004_GetWarpTime() >= gOv004_WarpDeadline) {
            result = -3;
            break;
        }
        if (gOv004_WarpStopping != 0) {
            result = -8;
            break;
        }
        OS_Sleep(10);
        while ((message = Ov004_TakeWarpMessage()) != 0) {
            switch (message) {
            case 4:
            case 5:
            case 18:
            case 19:
                break;
            case 12:
                running = 0;
                result = 1;
                break;
            case 13:
                if (gOv004_WarpStopping != 0) {
                    running = 0;
                    result = -8;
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
            result = -2;
        } else {
            gOv004_WarpSocketsRunning = 1;
        }
    }
    return result;
}

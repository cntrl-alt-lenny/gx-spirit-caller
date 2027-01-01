#pragma thumb on
#include "game/ov004_aoss_key.h"
#include "game/ov004_network.h"
#include "game/ov004_setup_state.h"
#include "game/wireless_scan.h"
#include "ov004_aoss.h"

/* Joins a network: looks for its name, then connects to what was found. */
int Ov004_JoinAossNetwork(AossJoin *join, AossScanList *out) {
    int running;
    int result;
    int tries;
    int connected;
    u32 mode;
    void *message;
    ClientTimer alarm;

    running = 1;
    connected = 0;
    result = -1;
    if (join->security == 0) {
        mode = 0x80000;
    } else if (join->security == 1) {
        mode = 0xc0000;
    }
    MI_CpuFill8(&gOv004_AossWepKey, 0, sizeof(gOv004_AossWepKey));
    if (join->keyLength == 5) {
        gOv004_AossWepKey.size = 1;
    } else if (join->keyLength == 13) {
        gOv004_AossWepKey.size = 2;
    } else if (join->keyLength == 16) {
        gOv004_AossWepKey.size = 3;
    } else {
        return -1;
    }
    gOv004_AossWepKey.index = 0;
    MI_CpuCopyBytes(join->key, gOv004_AossWepKey.key, join->keyLength);
    WCM_ClearApList();
    if (Ov004_StartAossWcmScan(0, join->name, join->nameLength, 0x30bffe) != 0) {
        tries = 0;
        OS_CreateAlarm(&alarm);
        OS_SetAlarm(&alarm, MS_TO_TICKS(8000), Ov004_PostAossAlarm,
                    (void *)DRIVER_MESSAGE_JOIN_ALARM);
        mode |= 0x30000;
        do {
            OS_ReceiveMessage(&gOv004_AossMessageQueue, &message, 1);
            switch ((u32)message) {
            case DRIVER_MESSAGE_JOIN_ALARM:
                if (!connected) {
                    running = 0;
                }
                break;
            case DRIVER_MESSAGE_FOUND:
                if (!connected) {
                    Os_CancelAlarm(&alarm);
                    if (Ov004_CopyAossScan(&gOv004_AossFoundNetwork, 1) != 1) {
                        running = 0;
                        break;
                    }
                    Ov004_SetAossNetworkName(join, &gOv004_AossFoundNetwork);
                    if (Ov004_JoinAossWcm(&gOv004_AossFoundNetwork, &gOv004_AossWepKey,
                                          mode) == 0) {
                        running = 0;
                        break;
                    }
                    connected = 1;
                }
                break;
            case DRIVER_MESSAGE_SCAN_ENDED:
                Ov004_SetAossNetworkName(join, &gOv004_AossFoundNetwork);
                if (Ov004_JoinAossWcm(&gOv004_AossFoundNetwork, &gOv004_AossWepKey, mode) == 0) {
                    running = 0;
                }
                break;
            case DRIVER_MESSAGE_JOINED:
                result = 0;
                running = 0;
                break;
            case DRIVER_MESSAGE_JOIN_FAILED:
                tries++;
                if (tries < 3) {
                    if (Ov004_JoinAossWcm(&gOv004_AossFoundNetwork, &gOv004_AossWepKey,
                                          mode) == 0) {
                        running = 0;
                    }
                } else {
                    running = 0;
                }
                break;
            case DRIVER_MESSAGE_SCAN_ROUND:
            case DRIVER_MESSAGE_SCAN_STARTED:
            case DRIVER_MESSAGE_SCAN_ALARM:
                break;
            default:
                running = 0;
                break;
            }
        } while (running);
        Os_CancelAlarm(&alarm);
        while (OS_ReceiveMessage(&gOv004_AossMessageQueue, &message, 0) == 1) {}
    }
    Ov004_FillAossJoinedList(out, &gOv004_AossFoundNetwork, result == 0 ? 1 : 0);
    return result;
}

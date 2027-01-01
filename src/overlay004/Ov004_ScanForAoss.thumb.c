#pragma thumb on
#include "ov004_aoss.h"

/* Scans for networks and returns the list in newly allocated memory. */
int Ov004_ScanForAoss(AossScanList **out) {
    int result;
    int running;
    ClientNetwork *buffer;
    ClientNetwork *desc;
    AossScanList *list;
    int ending;
    int count;
    int tries;
    int i;
    void *message;
    ClientTimer alarm;

    ending = 0;
    result = -1;
    running = 1;
    count = 0;
    tries = 0;
    if (gOv004_AossMallocFunc == 0 || gOv004_AossFreeFunc == 0) {
        return -1;
    }
    desc = gOv004_AossMallocFunc(0x40 * sizeof(ClientNetwork));
    if (desc == 0) {
        return -1;
    }
    buffer = desc;
    if (Ov004_StartAossWcmScan(0, 0, 0, 0x30bffe) != 0) {
        OS_CreateAlarm(&alarm);
        OS_SetAlarm(&alarm, MS_TO_TICKS(8000), Ov004_PostAossAlarm,
                    (void *)DRIVER_MESSAGE_SCAN_ALARM);
        do {
            OS_ReceiveMessage(&gOv004_AossMessageQueue, &message, 1);
            switch ((u32)message) {
            case DRIVER_MESSAGE_SCAN_ALARM:
                if (!ending) {
                    if (tries != 0) {
                        count = Ov004_CopyAossScan(desc, 0x40);
                    }
                    if (Ov004_EndAossWcmScan() == 0) {
                        goto cancelScanAlarm;
                    }
                    ending = 1;
                }
                break;
            case DRIVER_MESSAGE_FOUND:
                if (!ending) {
                    if (tries < 8) {
                        tries++;
                    } else {
                        count = Ov004_CopyAossScan(desc, 0x40);
                        if (Ov004_EndAossWcmScan() == 0) {
                            goto cancelScanAlarm;
                        }
                        ending = 1;
                    }
                }
                break;
            case DRIVER_MESSAGE_SCAN_ENDED:
                running = 0;
                result = 0;
                break;
            case DRIVER_MESSAGE_SCAN_ROUND:
            case DRIVER_MESSAGE_SCAN_STARTED:
            case DRIVER_MESSAGE_JOIN_ALARM:
                break;
            case DRIVER_MESSAGE_JOINED:
            case DRIVER_MESSAGE_JOIN_FAILED:
            default:
                goto cancelScanAlarm;
            }
        } while (running);
        if (count != 0) {
            list =
                gOv004_AossMallocFunc((count - 1) * sizeof(AossScanEntry) + sizeof(AossScanList));
            if (list == 0) {
                goto cancelScanAlarm;
            }
        } else {
            list = gOv004_AossMallocFunc(sizeof(AossScanList));
            if (list == 0) {
                goto cancelScanAlarm;
            }
        }
        *out = list;
        list->count = count;
        for (i = 0; i < count; i++) {
            Ov004_FillAossScanEntry(desc, &list->entries[i]);
            desc++;
        }
cancelScanAlarm:
        Os_CancelAlarm(&alarm);
        while (OS_ReceiveMessage(&gOv004_AossMessageQueue, &message, 0) == 1) {}
    }
    gOv004_AossFreeFunc(buffer);
    return result;
}

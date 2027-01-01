#pragma thumb on
#include "ov004_warp.h"

/* Scans until the access point has opened its network, up to 30 times. A scan ends when no new
 * network comes for 2 seconds. Returns WARP_OK, or the error. */
int Ov004_FindWarpAccessPoint(void) {
    int tries;
    int i;
    int n;                  /* the entry to fill, then an answer: two variables would not match */
    int size;
    WarpAccessPointList *found;
    WarpAccessPointList *before = 0;
    int result = WARP_NO_MEMORY;
    int index = 0;
    int running;
    int count;
    int message;
    int networks;
    ClientNetwork *desc;
    WarpAccessPoint *entry;
    char text[0x20];
    ClientTimer alarm;

    size = gOv004_WarpScanLimit * sizeof(WarpAccessPoint) + sizeof(WarpAccessPointList);
    found = Ov004_WarpCalloc(1, size);
    if (found == 0) {
        goto freeScanResults;
    }
    before = Ov004_WarpCalloc(1, size);
    if (before == 0) {
        goto freeScanResults;
    }
    for (tries = 0; tries < 30 && gOv004_WarpStopping == 0; tries++) {
        if (Ov004_GetWarpTime() >= gOv004_WarpDeadline) {
            break;
        }
        if (Ov004_StartWarpWcmScan(0, 0, 0, 0x30bffe) == 0) {
            result = WARP_NO_NETWORK;
            goto freeScanResults;
        }
        OS_CreateAlarm(&alarm);
        OS_SetAlarm(&alarm, MS_TO_TICKS(2000), Ov004_PostWarpAlarm,
                    (void *)DRIVER_MESSAGE_SCAN_ALARM);
        running = 1;
        count = 0;
        do {
            OS_Sleep(10);
            if (Ov004_GetWarpTime() >= gOv004_WarpDeadline) {
                break;
            }
            if (gOv004_WarpStopping != 0) {
                break;
            }
            while ((message = Ov004_TakeWarpMessage()) != 0) {
                switch (message) {
                case DRIVER_MESSAGE_SCAN_ALARM:
                    running = 0;
                    break;
                case DRIVER_MESSAGE_FOUND:
                    networks = Ov004_CopyWarpScan(gOv004_WarpScans, gOv004_WarpScanLimit);
                    if (networks > count) {
                        count = networks;
                        Os_CancelAlarm(&alarm);
                        OS_SetAlarm(&alarm, MS_TO_TICKS(2000), Ov004_PostWarpAlarm,
                                    (void *)DRIVER_MESSAGE_SCAN_ALARM);
                    }
                    break;
                case DRIVER_MESSAGE_SCAN_ENDED:
                    running = 0;
                    break;
                case DRIVER_MESSAGE_SCAN_ROUND:
                case DRIVER_MESSAGE_SCAN_STARTED:
                case DRIVER_MESSAGE_JOIN_ALARM:
                    break;
                /* These end it like any other; they are listed for the jump table. */
                case DRIVER_MESSAGE_JOINED:
                case DRIVER_MESSAGE_JOIN_FAILED:
                default:
                    running = 0;
                    break;
                }
            }
        } while (running);
        Os_CancelAlarm(&alarm);
        while (Ov004_TakeWarpMessage() != 0) {
        }
        if (gOv004_WarpStopping != 0) {
            break;
        }
        n = 0;
        if (count >= gOv004_WarpScanLimit) {
            result = WARP_TOO_MANY;
            goto freeScanResults;
        }
        for (i = 0, desc = gOv004_WarpScans; i < count; i++, desc++) {
            memcpy(found->entries[n].name, desc->name, 0x20);
            found->entries[n].nameLength = desc->nameBytes;
            found->entries[n].name[desc->nameBytes] = 0;
            found->entries[n].encrypted = (desc->flags & 0x10) ? 1 : 0;
            __memcpy(&found->entries[n].bssid, desc->address, sizeof(WarpMac));
            n++;
        }
        found->count = count;
        if (gOv004_WarpStep != WARP_STEP_STARTED) {
            n = Ov004_CompareWarpScans(found, before, &index);
            if (n != 0) {
                entry = &found->entries[index];
                gOv004_WarpNetworkIndex = index;
                strcpy(gOv004_WarpPeerName, (char *)entry->name);
                __memcpy(&gOv004_WarpPeerMac, &entry->bssid, sizeof(gOv004_WarpPeerMac));
                Ov004_FormatWarpMac(text, &gOv004_WarpPeerMac);
                break;
            }
        }
        memcpy(before, found, size);
        gOv004_WarpStep = WARP_STEP_SCANNED;
        Ov004_ReportWarpStatus();
    }
    if (tries >= 30 || Ov004_GetWarpTime() > gOv004_WarpDeadline) {
        result = WARP_NOT_FOUND;
    } else if (gOv004_WarpStopping != 0) {
        result = WARP_STOPPED;
    } else {
        result = WARP_OK;
    }
freeScanResults:
    if (found != 0) {
        Ov004_WarpFree(found);
    }
    if (before != 0) {
        Ov004_WarpFree(before);
    }
    return result;
}

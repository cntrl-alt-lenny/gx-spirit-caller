#pragma thumb on
#include "ov004_warp.h"

/* Our own message, from an alarm: no new network for 2 seconds. */
#define QUIET_ALARM 19

/* Scans until the access point has opened its network, up to 30 times. Returns 1, or
 * the error below 0. */
int Ov004_FindWarpAccessPoint(void) {
    int tries;
    int i;
    int n;                  /* the entry to fill, then an answer: two variables would not match */
    int size;
    WarpAccessPointList *found;
    WarpAccessPointList *before = 0;
    int result = -1;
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
            result = -2;
            goto freeScanResults;
        }
        OS_CreateAlarm(&alarm);
        OS_SetAlarm(&alarm, MS_TO_TICKS(2000), Ov004_PostWarpAlarm, (void *)QUIET_ALARM);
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
                case QUIET_ALARM:
                    running = 0;
                    break;
                case 5:         /* a scan reported a result */
                    networks = Ov004_CopyWarpScan(gOv004_WarpScans, gOv004_WarpScanLimit);
                    if (networks > count) {
                        count = networks;
                        Os_CancelAlarm(&alarm);
                        OS_SetAlarm(&alarm, MS_TO_TICKS(2000), Ov004_PostWarpAlarm,
                                    (void *)QUIET_ALARM);
                    }
                    break;
                case 10:        /* the driver is idle again */
                    running = 0;
                    break;
                case 4:
                case 8:
                case 18:
                    break;
                /* These end it like any other; they are listed for the jump table. */
                case 12:
                case 13:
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
            result = -6;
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
        if (gOv004_WarpStep != 1) {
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
        gOv004_WarpStep = 2;
        Ov004_ReportWarpStatus();
    }
    if (tries >= 30 || Ov004_GetWarpTime() > gOv004_WarpDeadline) {
        result = -3;
    } else if (gOv004_WarpStopping != 0) {
        result = -8;
    } else {
        result = 1;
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

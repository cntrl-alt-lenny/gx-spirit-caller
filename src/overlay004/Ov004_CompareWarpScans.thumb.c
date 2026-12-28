#pragma thumb on
#include "ov004_warp.h"

/* Looks for the access point whose button was pressed: one that has opened its
 * network since the scan before, or a new open network named "******". */
int Ov004_CompareWarpScans(WarpAccessPointList *found, WarpAccessPointList *before, int *index) {
    int hit = 0;
    int result = 0;
    char name[0x22];
    char other[0x22];
    WarpAccessPoint *now = found->entries;
    WarpAccessPoint *old = before->entries;
    int isOpen;
    int wasOpen;
    u32 count;
    u32 length;
    u32 i;
    u32 j;

    for (i = 0; i < found->count; i++) {
        __builtin__clear(name, sizeof(name));
        memcpy(name, now->name, 0x20);
        name[now->nameLength] = 0;
        j = 0;
        count = before->count;
        if (j < count) {
            length = now->nameLength;
            do {
                if (length == 0 || length > 0x20) {
                    break;
                }
                if (length == 1 && (now->name[0] == 0 || now->name[0] == ' ')) {
                    break;
                }
                if (memcmp(name, old->name, Runtime_GetStringLength(name)) == 0 &&
                    memcmp(&now->bssid, &old->bssid, 4) == 0 && now->encrypted != old->encrypted &&
                        now->encrypted == 0) {
                    hit = 1;
                    break;
                }
                old++;
                j++;
            } while (j < count);
        }
        if (hit) {
            break;
        }
        now++;
        old = before->entries;
    }
    if (hit == 0) {
        __builtin__clear(other, sizeof(other));
        isOpen = 0;
        wasOpen = 0;
        now = found->entries;
        old = before->entries;
        for (j = 0; j < before->count; j++) {
            memcpy(other, old->name, 0x20);
            other[old->nameLength] = 0;
            if (memcmp(other, gOv004_WarpNetworkName, Runtime_GetStringLength(gOv004_WarpNetworkName)) == 0 &&
                old->encrypted == 0) {
                wasOpen = 1;
                break;
            }
            old++;
        }
        for (i = 0; i < found->count; i++) {
            memcpy(other, now->name, 0x20);
            other[now->nameLength] = 0;
            if (Runtime_GetStringLength(other) == Runtime_GetStringLength(gOv004_WarpNetworkName) &&
                memcmp(other, gOv004_WarpNetworkName, Runtime_GetStringLength(gOv004_WarpNetworkName)) == 0 &&
                    now->encrypted == 0) {
                isOpen = 1;
                break;
            }
            now++;
        }
        if (isOpen && !wasOpen) {
            hit = 1;
        }
    }
    if (hit) {
        *index = i;
        result = 1;
    }
    return result;
}

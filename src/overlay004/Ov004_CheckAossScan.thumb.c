#pragma thumb on
#include "ov004_aoss.h"

/* Counts the networks in use named "ESSID-AOSS". Returns AOSS_SCAN_.... */
int Ov004_CheckAossScan(AossScanList *list) {
    int i;
    int count;
    int result;
    int found;

    found = result = 0;
    count = list->count;
    if (count == 0) {
        return AOSS_SCAN_NONE;
    }
    if ((u32)count > 64) {
        count = 64;
    }
    for (i = 0; i < count; i++) {
        if ((list->entries[i].flags & 1) &&
            list->entries[i].length == Ov004_AossStrlen(gOv004_AossNetworkName) &&
                Ov004_AossMemcmp(list->entries[i].name, gOv004_AossNetworkName,
                                 Ov004_AossStrlen(gOv004_AossNetworkName)) == 0) {
            found++;
        }
    }
    if (found > 1) {
        result = AOSS_SCAN_SEVERAL;
    }
    if (found == 0) {
        result = AOSS_SCAN_NONE;
    }
    return result;
}

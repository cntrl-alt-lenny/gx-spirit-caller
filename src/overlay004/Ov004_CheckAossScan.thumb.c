#pragma thumb on
#include "ov004_aoss.h"

/* Counts the networks in use named "ESSID-AOSS". Returns 0 for exactly one, 4
 * for several and 5 for none. */
int Ov004_CheckAossScan(AossScanList *list) {
    int i;
    int count;
    int result;
    int found;

    found = result = 0;
    count = list->count;
    if (count == 0) {
        return 5;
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
        result = 4;
    }
    if (found == 0) {
        result = 5;
    }
    return result;
}

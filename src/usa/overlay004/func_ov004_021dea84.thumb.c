#pragma thumb on
#include "ov004_aoss.h"
/* Copies the networks found. Returns how many there are. */
int func_ov004_021dea84(WMBssDesc *desc, int count) {
    int i;
    int found;
    WCM_LockApList(1);
    found = WCM_CountApList();
    if (found > 0) {
        for (i = 0; i < found; i++, desc++) {
            if (i >= count) break;
            Copy32(WCM_PointApList(i), desc, sizeof(*desc));
        }
    }
    WCM_LockApList(0);
    return found;
}

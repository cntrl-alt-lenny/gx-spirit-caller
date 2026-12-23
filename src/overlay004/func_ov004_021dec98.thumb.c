#pragma thumb on
#include "ov004_aoss.h"
/* Copies the networks found. Returns how many there are. */
int func_ov004_021dec98(WMBssDesc *desc, int count) {
    int i;
    int found;
    func_0207c7d0(1);
    found = func_0207c86c();
    if (found > 0) {
        for (i = 0; i < found; i++, desc++) {
            if (i >= count) break;
            Copy32(func_0207c758(i), desc, sizeof(*desc));
        }
    }
    func_0207c7d0(0);
    return found;
}

#pragma thumb on
#include "ov004_aoss.h"
/* Copies the networks found. Returns how many there are. */
int func_ov004_021dea84(WMBssDesc *desc, int count) {
    int i;
    int found;
    func_0207c6e8(1);
    found = func_0207c784();
    if (found > 0) {
        for (i = 0; i < found; i++, desc++) {
            if (i >= count) break;
            Copy32(func_0207c670(i), desc, sizeof(*desc));
        }
    }
    func_0207c6e8(0);
    return found;
}

#include "ov004_wifi.h"

void func_ov004_021f0378(UiTask *task, void *arg)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (data_ov004_02293bd4->litTimers[i] != 0) {
            data_ov004_02293bd4->litTimers[i]--;
            if (data_ov004_02293bd4->litTimers[i] == 0) {
                func_ov004_021f1728();
            }
        }
    }
}

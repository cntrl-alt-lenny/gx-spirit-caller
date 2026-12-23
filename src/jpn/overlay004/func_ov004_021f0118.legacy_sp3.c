#include "ov004_wifi.h"

void func_ov004_021f0118(UiTask *task, void *arg)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (data_ov004_02293974->litTimers[i] != 0) {
            data_ov004_02293974->litTimers[i]--;
            if (data_ov004_02293974->litTimers[i] == 0) {
                func_ov004_021f14c8();
            }
        }
    }
}

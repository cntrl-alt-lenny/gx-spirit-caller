#include "ov004_wifi.h"

void func_ov004_021e39a4(void) {
    int i;
    for (i = 0; i < 4; i++) {
        if (data_ov004_022938b0[i] != 0) {
            func_ov004_021fe224(data_ov004_022938b0[i]);
            data_ov004_022938b0[i] = 0;
        }
    }
}

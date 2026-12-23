#include "ov004_wifi.h"

extern UiRect data_ov004_022094d4[];

void func_ov004_021f49fc(void) {
    unsigned int i;

    for (i = 0; i < 7; i++) {
        if (func_ov004_021ff9f0(&data_ov004_022094d4[i])) {
            func_ov004_021e347c(1);
            data_ov004_02293990 = i;
            func_ov004_021f4598();
            return;
        }
    }

    if (func_ov004_021ffb10(1)) {
        func_ov004_021e347c(1);
    } else if (func_ov004_021ffb10(2)) {
        func_ov004_021e347c(0);
    } else if (func_ov004_021ffaec(0x40)) {
        func_ov004_021f4378(1);
    } else if (func_ov004_021ffaec(0x80)) {
        func_ov004_021f4378(3);
    } else if (func_ov004_021ffaec(0x20)) {
        func_ov004_021f4378(0);
    } else if (func_ov004_021ffaec(0x10)) {
        func_ov004_021f4378(2);
    }
}

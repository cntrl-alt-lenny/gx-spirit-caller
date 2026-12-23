#include "ov004_wifi.h"

void func_ov004_02200420(void) {
    int i;

    data_ov004_02293a54 = func_ov004_021ff71c(0x340, 4);
    for (i = 0; i < 2; i++) {
        data_ov004_02293a54[i].pool = func_ov004_021fe790(0x20, &data_ov004_02293a54[i], 0xc);
        data_ov004_02293a54[i].list = func_ov004_02200064();
        data_ov004_02293a54[i].first.tile = 0x300;
        data_ov004_02293a54[i].last.tile = 0x400;
        func_ov004_021fffa4(data_ov004_02293a54[i].list, &data_ov004_02293a54[i].first);
        func_ov004_021fffb4(data_ov004_02293a54[i].list, &data_ov004_02293a54[i].last);
    }
}

#include "ov004_wifi.h"

void func_ov004_02200680(void) {
    int i;

    data_ov004_02293cb4 = func_ov004_021ff97c(0x340, 4);
    for (i = 0; i < 2; i++) {
        data_ov004_02293cb4[i].pool = func_ov004_021fe9f0(0x20, &data_ov004_02293cb4[i], 0xc);
        data_ov004_02293cb4[i].list = func_ov004_022002c4();
        data_ov004_02293cb4[i].first.tile = 0x300;
        data_ov004_02293cb4[i].last.tile = 0x400;
        func_ov004_02200204(data_ov004_02293cb4[i].list, &data_ov004_02293cb4[i].first);
        func_ov004_02200214(data_ov004_02293cb4[i].list, &data_ov004_02293cb4[i].last);
    }
}

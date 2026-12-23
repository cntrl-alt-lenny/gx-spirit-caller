#include "ov004_wifi.h"

extern unsigned char data_ov004_022097f8[];

void func_ov004_02200a30(void) {
    int i;

    data_ov004_02293a8c = func_ov004_021ff740(0x80, 4);
    for (i = 0; i < 2; i++) {
        data_ov004_02293a8c[i].capacity = data_ov004_022097f8[i];
        data_ov004_02293a8c[i].tasks = func_ov004_021ff740(data_ov004_022097f8[i] * 0x14, 4);
        data_ov004_02293a8c[i].pool = func_ov004_021fe790(data_ov004_022097f8[i], data_ov004_02293a8c[i].tasks, 0x14);
        data_ov004_02293a8c[i].removed = func_ov004_021fe7d0(data_ov004_022097f8[i]);
        data_ov004_02293a8c[i].list = func_ov004_02200064();
        data_ov004_02293a8c[i].first.priority = 0;
        data_ov004_02293a8c[i].last.priority = 0xff;
        func_ov004_021fffa4(data_ov004_02293a8c[i].list, &data_ov004_02293a8c[i].first);
        func_ov004_021fffb4(data_ov004_02293a8c[i].list, &data_ov004_02293a8c[i].last);
        data_ov004_02293a8c[i].enabled = 1;
    }
}

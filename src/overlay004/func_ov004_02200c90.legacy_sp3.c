#include "ov004_wifi.h"

extern unsigned char data_ov004_02209a58[];

void func_ov004_02200c90(void) {
    int i;

    data_ov004_02293cec = func_ov004_021ff9a0(0x80, 4);
    for (i = 0; i < 2; i++) {
        data_ov004_02293cec[i].capacity = data_ov004_02209a58[i];
        data_ov004_02293cec[i].tasks = func_ov004_021ff9a0(data_ov004_02209a58[i] * 0x14, 4);
        data_ov004_02293cec[i].pool = func_ov004_021fe9f0(data_ov004_02209a58[i], data_ov004_02293cec[i].tasks, 0x14);
        data_ov004_02293cec[i].removed = func_ov004_021fea30(data_ov004_02209a58[i]);
        data_ov004_02293cec[i].list = func_ov004_022002c4();
        data_ov004_02293cec[i].first.priority = 0;
        data_ov004_02293cec[i].last.priority = 0xff;
        func_ov004_02200204(data_ov004_02293cec[i].list, &data_ov004_02293cec[i].first);
        func_ov004_02200214(data_ov004_02293cec[i].list, &data_ov004_02293cec[i].last);
        data_ov004_02293cec[i].enabled = 1;
    }
}

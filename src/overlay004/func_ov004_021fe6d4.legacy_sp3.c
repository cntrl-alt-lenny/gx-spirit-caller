#include "ov004_wifi.h"

void func_ov004_021fe6d4(void) {
    int i;

    data_ov004_02293c74 = func_ov004_021ff97c(0x450, 4);
    for (i = 0; i < 2; i++) {
        data_ov004_02293c74[i].pool = func_ov004_021fe9f0(0x20, data_ov004_02293c74[i].sprites, 0x10);
        data_ov004_02293c74[i].list = func_ov004_022002c4();
        data_ov004_02293c74[i].first.oam = func_ov004_022002f8(i, 0x40);
        data_ov004_02293c74[i].last.oam = func_ov004_022002f8(i, 0x7f) + 1;
        func_ov004_02200204(data_ov004_02293c74[i].list, &data_ov004_02293c74[i].first);
        func_ov004_02200214(data_ov004_02293c74[i].list, &data_ov004_02293c74[i].last);
    }
}

#include "ov004_wifi.h"

void func_ov004_021fe474(void) {
    int i;

    data_ov004_02293a14 = func_ov004_021ff71c(0x450, 4);
    for (i = 0; i < 2; i++) {
        data_ov004_02293a14[i].pool = func_ov004_021fe790(0x20, data_ov004_02293a14[i].sprites, 0x10);
        data_ov004_02293a14[i].list = func_ov004_02200064();
        data_ov004_02293a14[i].first.oam = func_ov004_02200098(i, 0x40);
        data_ov004_02293a14[i].last.oam = func_ov004_02200098(i, 0x7f) + 1;
        func_ov004_021fffa4(data_ov004_02293a14[i].list, &data_ov004_02293a14[i].first);
        func_ov004_021fffb4(data_ov004_02293a14[i].list, &data_ov004_02293a14[i].last);
    }
}

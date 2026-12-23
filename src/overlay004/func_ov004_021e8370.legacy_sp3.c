#include "ov004_wifi.h"

extern const ShareParams data_ov004_0220a87c;

void func_ov004_021e8370(void (*arg)(int event)) {
    data_ov004_02293b54 = func_ov004_021ff9a0(0x1e2a4, 0x20);
    data_ov004_02293b54->callback = arg;
    data_ov004_02293b54->missedEvent = 0;
    data_ov004_02293b54->closing = 0;
    {
        ShareParams params = data_ov004_0220a87c;

        params.name = func_ov004_021e7f04(data_ov004_02293b5c, 0);
        params.introduction = func_ov004_021e7f04(data_ov004_02293b5c, 1);
        params.id = func_ov004_021e78d0() + 0x31;
        func_ov004_021fdbd8((ShareWork *)data_ov004_02293b54->link, &params);
    }
    if (func_ov004_021fd9d8() == 0) {
        func_02093bfc();
    }
    data_ov004_02293b54->task = func_ov004_02200b60(0, func_ov004_021e800c, 0, 0x78);
}

#include "ov004_wifi.h"

extern const ShareParams data_ov004_0220a61c;

void func_ov004_021e815c(void (*arg)(int event)) {
    data_ov004_022938f4 = func_ov004_021ff740(0x1e2a4, 0x20);
    data_ov004_022938f4->callback = arg;
    data_ov004_022938f4->missedEvent = 0;
    data_ov004_022938f4->closing = 0;
    {
        ShareParams params = data_ov004_0220a61c;

        params.name = func_ov004_021e7cf0(data_ov004_022938fc, 0);
        params.introduction = func_ov004_021e7cf0(data_ov004_022938fc, 1);
        params.id = func_ov004_021e76bc() + 0x31;
        func_ov004_021fd978((ShareWork *)data_ov004_022938f4->link, &params);
    }
    if (func_ov004_021fd778() == 0) {
        func_02093b08();
    }
    data_ov004_022938f4->task = func_ov004_02200900(0, func_ov004_021e7df8, 0, 0x78);
}

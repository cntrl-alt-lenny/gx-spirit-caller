#include "ov004_wifi.h"

extern char data_ov004_0220b3a0[];

u16 func_ov004_021fbfa4(void) {
    if (data_ov004_02293c68->state != 7) {
        func_02093bfc();
    }
    func_ov004_021fcc30(1);
    data_ov004_02293c68->channel = func_ov004_021fbeac(data_ov004_02293c68->quietChannels);
    if (data_ov004_02293c64 != 0) {
        data_ov004_02293c64(0x8000000, data_ov004_0220b3a0, data_ov004_02293c68->channel);
    }
    return data_ov004_02293c68->channel;
}

#include "ov004_wifi.h"

extern char data_ov004_0220b140[];

u16 func_ov004_021fbd44(void) {
    if (data_ov004_02293a08->state != 7) {
        func_02093b08();
    }
    func_ov004_021fc9d0(1);
    data_ov004_02293a08->channel = func_ov004_021fbc4c(data_ov004_02293a08->quietChannels);
    if (data_ov004_02293a04 != 0) {
        data_ov004_02293a04(0x8000000, data_ov004_0220b140, data_ov004_02293a08->channel);
    }
    return data_ov004_02293a08->channel;
}

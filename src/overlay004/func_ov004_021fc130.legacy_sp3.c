#include "ov004_wifi.h"
#include <nitro/wm_state.h>

int func_ov004_021fc130(u16 channel) {
    int mask = WM_GetAllowedChannel();

    if (mask == 0x8000) {
        func_ov004_021fcc10(3);
        func_ov004_021fcc30(9);
        return 3;
    }
    if (mask == 0) {
        func_ov004_021fcc10(0x16);
        func_ov004_021fcc30(9);
        return 0x18;
    }
    while (!((1 << (channel - 1)) & mask)) {
        channel++;
        if (channel > 0x10) {
            return 0x18;
        }
    }
    return (unsigned short)func_ov004_021fc02c(func_ov004_021fc054, channel);
}

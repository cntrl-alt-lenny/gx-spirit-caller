#include "ov004_wifi.h"
#include <nitro/wm_state.h>

int Ov004_MeasureNextWhChannel(u16 channel) {
    int mask = WM_GetAllowedChannel();

    if (mask == 0x8000) {
        Ov004_SetWhError(3);
        Ov004_SetWhState(9);
        return 3;
    }
    if (mask == 0) {
        Ov004_SetWhError(0x16);
        Ov004_SetWhState(9);
        return 0x18;
    }
    while (!((1 << (channel - 1)) & mask)) {
        channel++;
        if (channel > 0x10) {
            return 0x18;
        }
    }
    return (u16)Ov004_MeasureWhChannel(Ov004_HandleWhChannelMeasured, channel);
}

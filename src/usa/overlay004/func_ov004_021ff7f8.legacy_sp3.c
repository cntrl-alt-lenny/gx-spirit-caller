#include "ov004_wifi.h"
#include <nitro/pm.h>

extern u8 data_ov004_02293a2c;

static inline int DetectFold(void)
{
    return (*(u16 *)0x027fffa8 & 0x8000) >> 15;
}

void func_ov004_021ff7f8(void)
{
    if (data_ov004_02293a2c) {
        if (DetectFold()) {
            return;
        }
        if (PM_SetLCDPower(1)) {
            data_ov004_02293a2c = 0;
        }
    } else {
        if (!DetectFold()) {
            return;
        }
        if (PM_SetLCDPower(0)) {
            data_ov004_02293a2c = 1;
        }
    }
}

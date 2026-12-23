#include "ov004_wifi.h"

extern u8 data_ov004_02293a2c;
extern int func_0209a970(int);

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
        if (func_0209a970(1)) {
            data_ov004_02293a2c = 0;
        }
    } else {
        if (!DetectFold()) {
            return;
        }
        if (func_0209a970(0)) {
            data_ov004_02293a2c = 1;
        }
    }
}

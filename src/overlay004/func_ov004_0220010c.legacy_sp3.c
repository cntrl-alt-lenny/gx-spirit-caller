#include "ov004_wifi.h"

extern u32 data_027e0000[];

void func_ov004_0220010c(void)
{
    func_ov004_02200b7c(1);
    *(u32 *)((char *)data_027e0000 + 0x3ff8) |= 1;
}

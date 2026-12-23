#include "ov004_wifi.h"

extern unsigned char data_ov004_02293c10;

void func_ov004_021f65a0(void)
{
    data_ov004_02293c10 = 0;
    func_ov004_021f6504();
    func_ov004_021e3e68(8);
    func_ov004_021e3a0c(0x29);
    func_ov004_021f8be8(0x10);
    func_ov004_021e7958(func_ov004_021f64c8);
}

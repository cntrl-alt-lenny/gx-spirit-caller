#include "ov004_wifi.h"

extern unsigned char data_ov004_02293978;

void func_ov004_021f2d84(void)
{
    data_ov004_02293978 = 0;
    func_ov004_021f2ce8();
    func_ov004_021e3c34();
    func_ov004_021e37f8(0x25);
    func_ov004_021e2e1c(1);
    func_ov004_021e7744(func_ov004_021f2cac);
}

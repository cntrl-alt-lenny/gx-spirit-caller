#include "ov004_wifi.h"

extern unsigned char data_ov004_02293b68;

void func_ov004_021e9420(void)
{
    data_ov004_02293b68 = 0;
    func_ov004_021e9384();
    func_ov004_021e3e68(0x12);
    func_ov004_021e3834(0x3b, -1, 0);
    func_ov004_021e3a0c(0x17);
    func_ov004_021e7958(func_ov004_021e9328);
}

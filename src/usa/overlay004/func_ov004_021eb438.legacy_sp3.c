#include "ov004_wifi.h"

extern unsigned char data_ov004_02293928;

void func_ov004_021eb438(void)
{
    func_ov004_021eb39c();
    func_ov004_021e37f8(0x20);
    data_ov004_02293928 = func_ov004_021e3620(0x3c, -1, 0);
    func_ov004_021e7744(func_ov004_021eb32c);
}

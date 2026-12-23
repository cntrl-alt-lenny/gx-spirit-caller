#include "ov004_wifi.h"

extern unsigned char data_ov004_022939b4;

void func_ov004_021f6758(void)
{
    data_ov004_022939b4 = 0;
    func_ov004_021f6694();
    func_ov004_021e3c54(8);
    func_ov004_021e3620(0x38, -1, 0);
    func_ov004_021e38ac(1);
    func_ov004_021e37f8(0x27);
    func_ov004_021e7744(func_ov004_021f6638);
}

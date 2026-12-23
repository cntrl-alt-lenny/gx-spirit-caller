#include "ov004_wifi.h"

extern unsigned char data_ov004_02293908;

void func_ov004_021e920c(void)
{
    data_ov004_02293908 = 0;
    func_ov004_021e9170();
    func_ov004_021e3c54(0x12);
    func_ov004_021e3620(0x3b, -1, 0);
    func_ov004_021e37f8(0x17);
    func_ov004_021e7744(func_ov004_021e9114);
}

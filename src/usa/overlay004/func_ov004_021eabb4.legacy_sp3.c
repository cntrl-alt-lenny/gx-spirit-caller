#include "ov004_wifi.h"

extern unsigned char data_ov004_02293920;

void func_ov004_021eabb4(void)
{
    switch (func_ov004_021e349c()) {
    case 0:
        func_ov004_021f8988(7);
        break;
    case 1:
        func_ov004_021f8988(6);
        data_ov004_02293920 = 1;
        break;
    default:
        return;
    }
    func_ov004_021e7744(func_ov004_021eab8c);
}

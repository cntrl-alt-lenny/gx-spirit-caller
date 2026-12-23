#include "ov004_wifi.h"

extern unsigned char data_ov004_0229392c;

void func_ov004_021eb1d4(void)
{
    switch (func_ov004_021e349c()) {
    case 1:
        data_ov004_0229392c = 1;
        func_ov004_021f8988(6);
        break;
    case 0:
        data_ov004_0229392c = 0;
        func_ov004_021f8988(7);
        break;
    default:
        return;
    }
    func_ov004_021e7744(func_ov004_021eb1ac);
}

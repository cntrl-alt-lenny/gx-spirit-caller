#include "ov004_wifi.h"

extern unsigned char data_ov004_022939b4;

void func_ov004_021f64f8(void)
{
    switch (func_ov004_021e349c()) {
    case 0:
        func_ov004_021f8988(7);
        break;
    case 1:
        func_ov004_021f8988(6);
        data_ov004_022939b4 = 1;
        break;
    default:
        return;
    }
    func_ov004_021e7744(func_ov004_021f64d0);
}

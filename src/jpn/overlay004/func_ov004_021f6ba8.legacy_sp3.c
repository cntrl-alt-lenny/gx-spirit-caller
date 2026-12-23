#include "ov004_wifi.h"

extern unsigned char data_ov004_022939b8;

void func_ov004_021f6ba8(void)
{
    if (data_ov004_022939b8 != 0) {
        return;
    }
    if (func_ov004_021e349c() != 0) {
        return;
    }
    data_ov004_022939b8 = 2;
    func_ov004_021f8924();
    func_ov004_021f8988(7);
    func_ov004_021e7744(func_ov004_021f6b80);
}

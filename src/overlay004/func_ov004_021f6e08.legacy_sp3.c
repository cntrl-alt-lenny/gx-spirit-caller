#include "ov004_wifi.h"

extern unsigned char data_ov004_02293c18;

void func_ov004_021f6e08(void)
{
    if (data_ov004_02293c18 != 0) {
        return;
    }
    if (func_ov004_021e36b0() != 0) {
        return;
    }
    data_ov004_02293c18 = 2;
    func_ov004_021f8b84();
    func_ov004_021f8be8(7);
    func_ov004_021e7958(func_ov004_021f6de0);
}

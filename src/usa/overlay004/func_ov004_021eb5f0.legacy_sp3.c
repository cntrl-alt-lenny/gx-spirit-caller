#include "ov004_wifi.h"

extern unsigned char data_ov004_02293934;

void func_ov004_021eb5f0(void)
{
    if (func_ov004_021fa5bc() != 0) {
        return;
    }
    if (data_ov004_02293934 == 0) {
        func_ov004_021fe9e4(3, 1, 1, 8);
    }
    func_ov004_021fe9e4(3, 0, 0x15, 8);
    func_ov004_021e7744(func_ov004_021eb578);
}

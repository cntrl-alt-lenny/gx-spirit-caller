#include "ov004_wifi.h"

extern void func_ov004_021f6730(void);
extern unsigned char data_ov004_02293c14;

void func_ov004_021f6758(void)
{
    switch (func_ov004_021e36b0()) {
    case 0:
        func_ov004_021f8be8(7);
        break;
    case 1:
        func_ov004_021f8be8(6);
        data_ov004_02293c14 = 1;
        break;
    default:
        return;
    }
    func_ov004_021e7958(func_ov004_021f6730);
}

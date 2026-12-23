#include "ov004_wifi.h"

extern unsigned char data_ov004_02293c18;

void func_ov004_021f6a88(void) {
    switch (func_ov004_021fa838()) {
    case 1:
        data_ov004_02293c18 = 3;
        func_ov004_021f8be8(6);
        break;
    case 0:
        data_ov004_02293c18 = 1;
        func_ov004_021f8be8(7);
        break;
    default:
        return;
    }
    func_ov004_021fa84c();
    func_ov004_021e7958(func_ov004_021f6a10);
}

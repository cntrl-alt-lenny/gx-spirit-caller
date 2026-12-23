#include "ov004_wifi.h"

extern unsigned char data_ov004_02293c00;

void func_ov004_021f5468(void) {
    switch (func_ov004_021e36b0()) {
    case 0:
        func_ov004_021f8be8(7);
        break;
    case 1:
        func_ov004_021f8be8(6);
        func_ov004_021f5118();
        data_ov004_02293c00 = 1;
        break;
    default:
        return;
    }
    func_ov004_021e7958(func_ov004_021f5440);
}

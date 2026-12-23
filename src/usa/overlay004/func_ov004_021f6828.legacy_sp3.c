#include "ov004_wifi.h"

extern unsigned char data_ov004_022939b8;

void func_ov004_021f6828(void) {
    switch (func_ov004_021fa5d8()) {
    case 1:
        data_ov004_022939b8 = 3;
        func_ov004_021f8988(6);
        break;
    case 0:
        data_ov004_022939b8 = 1;
        func_ov004_021f8988(7);
        break;
    default:
        return;
    }
    func_ov004_021fa5ec();
    func_ov004_021e7744(func_ov004_021f67b0);
}

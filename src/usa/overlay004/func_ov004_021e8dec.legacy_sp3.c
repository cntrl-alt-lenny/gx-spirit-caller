#include "ov004_wifi.h"

extern unsigned char data_ov004_02293908;

void func_ov004_021e8dec(void) {
    switch (func_ov004_021fa5d8()) {
    case 1:
        func_ov004_021f8988(0xe);
        data_ov004_02293908 = 1;
        break;
    case 0:
        func_ov004_021f8988(7);
        break;
    default:
        return;
    }
    func_ov004_021fa5ec();
    func_ov004_021e7744(func_ov004_021e8dc0);
}

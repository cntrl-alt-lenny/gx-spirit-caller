#include "ov004_wifi.h"

void func_ov004_021ee0d0(void) {
    data_ov004_02293958->outcome = func_ov004_021fa5d8();
    switch (data_ov004_02293958->outcome) {
    case 0:
        func_ov004_021f8988(7);
        break;
    case 1:
        func_ov004_021f8988(0xe);
        break;
    default:
        return;
    }
    func_ov004_021fa5ec();
    func_ov004_021e7744(func_ov004_021ee020);
}

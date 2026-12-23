#include "ov004_wifi.h"

void func_ov004_021eed2c(void) {
    data_ov004_0229395c->outcome = func_ov004_021fa5d8();
    switch (data_ov004_0229395c->outcome) {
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
    func_ov004_021e7744(func_ov004_021eec78);
}

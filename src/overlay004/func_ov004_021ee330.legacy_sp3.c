#include "ov004_wifi.h"

void func_ov004_021ee330(void) {
    data_ov004_02293bb8->outcome = func_ov004_021fa838();
    switch (data_ov004_02293bb8->outcome) {
    case 0:
        func_ov004_021f8be8(7);
        break;
    case 1:
        func_ov004_021f8be8(0xe);
        break;
    default:
        return;
    }
    func_ov004_021fa84c();
    func_ov004_021e7958(func_ov004_021ee280);
}

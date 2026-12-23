#include "ov004_wifi.h"

void func_ov004_021eef8c(void) {
    data_ov004_02293bbc->outcome = func_ov004_021fa838();
    switch (data_ov004_02293bbc->outcome) {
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
    func_ov004_021e7958(func_ov004_021eeed8);
}

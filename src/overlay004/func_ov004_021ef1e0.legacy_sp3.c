#include "ov004_wifi.h"

void func_ov004_021ef1e0(void)
{
    if (func_ov004_021e7258() != 0) {
        return;
    }
    if (data_ov004_02293bbc->outcome == 0) {
        func_ov004_021e7958(func_ov004_021ef138);
    } else if (data_ov004_02293bbc->outcome == 2) {
        func_ov004_021fa898(6, 3, 1, -1, 0);
        func_ov004_021e7958(func_ov004_021eecb0);
    } else {
        func_ov004_021fa898(0x47, 2, 1, -1, 0);
        func_ov004_021e7958(func_ov004_021eef8c);
    }
}

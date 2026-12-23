#include "ov004_wifi.h"

extern u8 data_ov004_02293bdc;

void func_ov004_021f3198(void)
{
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    if (data_ov004_02293bdc == 0) {
        if (func_ov004_021fed24(1) != 0) {
            return;
        }
    }
    if (func_ov004_021e3650() == 0) {
        return;
    }
    func_ov004_021e2ff0();
    func_ov004_021feff8(0);
    if (data_ov004_02293bdc == 0) {
        func_ov004_021e37f0();
        func_ov004_021ff834(1, 1);
    }
    func_ov004_021e857c();
    if (data_ov004_02293bdc == 0) {
        func_ov004_021e7944(2, 1);
        func_ov004_021e7958(func_ov004_021f5860);
    } else {
        func_ov004_021e7944(0, 0);
        func_ov004_021e7958(func_ov004_021f3780);
    }
}

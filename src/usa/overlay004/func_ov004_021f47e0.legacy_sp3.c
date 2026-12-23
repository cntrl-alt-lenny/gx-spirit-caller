#include "ov004_wifi.h"

void func_ov004_021f47e0(void) {
    if (func_ov004_021feac4(1) != 0) {
        return;
    }
    if (data_ov004_02293994->outcome == 1) {
        if (data_ov004_02293990 == 3 || func_ov004_021f88a0()->data.status != 0xff) {
            func_ov004_021e34b0();
        }
    }
    func_ov004_021fe9e4(3, 1, 1, 8);
    func_ov004_021fe9e4(3, 0, 0x14, 8);
    func_ov004_021e7744(func_ov004_021f4620);
}

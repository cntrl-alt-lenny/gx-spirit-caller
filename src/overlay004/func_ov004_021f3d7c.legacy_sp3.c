#include "ov004_wifi.h"

extern u8 data_ov004_02293be8;

void func_ov004_021f3d7c(void)
{
    if (func_ov004_021fed24(1)) {
        return;
    }
    if (func_ov004_021fed24(0)) {
        return;
    }
    if (!func_ov004_021e3650()) {
        return;
    }
    while (!func_ov004_021f7d38()) {
    }
    func_ov004_021e2ff0();
    func_ov004_021feff8(0);
    func_ov004_021e37f0();
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x15);
    if (data_ov004_02293be8 != 1) {
        func_ov004_021f7f0c();
        func_ov004_021f85c0(func_ov004_021f8b00()->slot);
        func_ov004_021e7944(2, 1);
        func_ov004_021e7958(func_ov004_021f5860);
    } else {
        func_ov004_021e7944(0, 1);
        func_ov004_021e7908(0, 0);
        func_ov004_021e7958(func_ov004_021edf74);
    }
}

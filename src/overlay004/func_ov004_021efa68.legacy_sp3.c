#include "ov004_wifi.h"

void func_ov004_021efa68(void)
{
    int value;

    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    if (func_ov004_021e3650() == 0) {
        return;
    }
    func_ov004_021feff8(0);
    func_ov004_021e37f0();
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x15);
    func_ov004_021e78e0(0, &value);
    if (value != 0) {
        func_ov004_021e7944(2, 1);
        func_ov004_021e7958(func_ov004_021f50b0);
    } else {
        func_ov004_021e7944(2, 0);
        func_ov004_021e7908(0, 0);
        func_ov004_021f0190(0);
        func_ov004_021e7958(func_ov004_021f26e8);
    }
}

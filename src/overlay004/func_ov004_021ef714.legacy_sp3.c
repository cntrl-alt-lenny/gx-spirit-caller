#include "ov004_wifi.h"

void func_ov004_021ef714(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    func_ov004_021e7300();
    func_ov004_021f8be8(0x14);
    if (data_ov004_02293bbc->position == 0) {
        func_ov004_021e729c(0);
        func_ov004_021e7274(0);
    } else {
        if (func_ov004_021ef2f0(0x1a) != 0) {
            func_ov004_021e7288(0);
        }
        func_ov004_021e7274(0);
    }
    func_ov004_021e7958(func_ov004_021ef6e8);
}

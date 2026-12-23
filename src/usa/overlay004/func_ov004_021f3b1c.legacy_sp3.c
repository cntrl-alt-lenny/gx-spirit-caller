#include "ov004_wifi.h"

extern u8 data_ov004_02293988;

void func_ov004_021f3b1c(void)
{
    if (func_ov004_021feac4(1)) {
        return;
    }
    if (func_ov004_021feac4(0)) {
        return;
    }
    if (!func_ov004_021e343c()) {
        return;
    }
    while (!func_ov004_021f7ad8()) {
    }
    func_ov004_021e2ddc();
    func_ov004_021fed98(0);
    func_ov004_021e35dc();
    func_ov004_021ff5d4(1, 1);
    func_ov004_021ff5d4(0, 0x15);
    if (data_ov004_02293988 != 1) {
        func_ov004_021f7cac();
        func_ov004_021f8360(func_ov004_021f88a0()->slot);
        func_ov004_021e7730(2, 1);
        func_ov004_021e7744(func_ov004_021f5600);
    } else {
        func_ov004_021e7730(0, 1);
        func_ov004_021e76f4(0, 0);
        func_ov004_021e7744(func_ov004_021edd14);
    }
}

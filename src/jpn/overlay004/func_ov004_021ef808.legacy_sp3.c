#include "ov004_wifi.h"

void func_ov004_021ef808(void)
{
    int value;

    if (func_ov004_021feac4(1) != 0) {
        return;
    }
    if (func_ov004_021feac4(0) != 0) {
        return;
    }
    if (func_ov004_021e343c() == 0) {
        return;
    }
    func_ov004_021fed98(0);
    func_ov004_021e35dc();
    func_ov004_021ff5d4(1, 1);
    func_ov004_021ff5d4(0, 0x15);
    func_ov004_021e76cc(0, &value);
    if (value != 0) {
        func_ov004_021e7730(2, 1);
        func_ov004_021e7744(func_ov004_021f4e50);
    } else {
        func_ov004_021e7730(2, 0);
        func_ov004_021e76f4(0, 0);
        func_ov004_021eff30(0);
        func_ov004_021e7744(func_ov004_021f2488);
    }
}

#include "ov004_wifi.h"

extern u8 data_ov004_0229393c;

void func_ov004_021ebeb8(void) {
    if (func_ov004_021feac4(0) != 0) {
        return;
    }
    if (data_ov004_0229393c == 0) {
        if (func_ov004_021feac4(1) != 0) {
            return;
        }
    }
    if (func_ov004_021e343c() == 0) {
        return;
    }
    func_ov004_021e7504(data_ov004_0229393c != 0);
    func_ov004_021e2ddc();
    func_ov004_021fed98(0);
    if (data_ov004_0229393c == 0) {
        func_ov004_021e35dc();
        func_ov004_021ff5d4(1, 1);
    }
    func_ov004_021ff5d4(0, 0x15);
    if (data_ov004_0229393c == 0) {
        func_ov004_021e7730(2, 1);
        func_ov004_021e7744(func_ov004_021f5600);
    } else {
        func_ov004_021e7730(0, 0);
        func_ov004_021e7744(func_ov004_021ec60c);
    }
}

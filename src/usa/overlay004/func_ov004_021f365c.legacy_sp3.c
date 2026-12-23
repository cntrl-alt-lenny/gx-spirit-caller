#include "ov004_wifi.h"

extern unsigned char data_ov004_02293984;

void func_ov004_021f365c(void) {
    if (func_ov004_021feac4(0)) {
        return;
    }
    if (data_ov004_02293984 == 0) {
        if (func_ov004_021feac4(1)) {
            return;
        }
    }
    if (!func_ov004_021e343c()) {
        return;
    }
    func_ov004_021e2ddc();
    func_ov004_021fed98(0);
    if (data_ov004_02293984 == 0) {
        func_ov004_021e35dc();
        func_ov004_021ff5d4(1, 1);
    }
    func_ov004_021ff5d4(0, 0x15);
    if (data_ov004_02293984 == 0) {
        func_ov004_021e8368();
        func_ov004_021e7730(2, 1);
        func_ov004_021e7744(func_ov004_021f5600);
    } else {
        func_ov004_021e7730(0, 0);
        func_ov004_021e7744(func_ov004_021f2d84);
    }
}

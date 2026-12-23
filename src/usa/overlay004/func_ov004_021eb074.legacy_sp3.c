#include "ov004_wifi.h"

extern unsigned char data_ov004_0229392c;

void func_ov004_021eb074(void) {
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
    if (data_ov004_0229392c == 0) {
        func_ov004_021e35dc();
        func_ov004_021ff5d4(1, 1);
    }
    func_ov004_021ff5d4(0, 0x15);
    if (data_ov004_0229392c == 0) {
        func_ov004_021e7730(0, 1);
        func_ov004_021e7744(func_ov004_021ea130);
    } else {
        func_ov004_021e7730(0, 1);
        func_ov004_021e7744(func_ov004_021ebd2c);
    }
}

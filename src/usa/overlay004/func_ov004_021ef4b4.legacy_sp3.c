#include "ov004_wifi.h"

void func_ov004_021ef4b4(void) {
    if (func_ov004_021feac4(1) != 0) {
        return;
    }
    if (func_ov004_021feac4(0) != 0) {
        return;
    }
    func_ov004_021e70ec();
    func_ov004_021f8988(0x14);
    if (data_ov004_0229395c->position == 0) {
        func_ov004_021e7088(0);
        func_ov004_021e7060(0);
    } else {
        if (func_ov004_021ef090(0x1a) != 0) {
            func_ov004_021e7074(0);
        }
        func_ov004_021e7060(0);
    }
    func_ov004_021e7744(func_ov004_021ef488);
}

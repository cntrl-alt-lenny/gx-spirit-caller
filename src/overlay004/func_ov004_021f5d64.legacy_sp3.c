#include "ov004_wifi.h"

extern u8 data_ov004_02293c08;

void func_ov004_021f5d64(void) {
    int mode;

    data_ov004_02293c08 = 0;
    func_ov004_021f5ca0();
    func_ov004_021e78e0(0, &mode);
    if (mode == 0) {
        func_ov004_021e3834(0x31, -1, 0);
    }
    func_ov004_021e3ac0(2);
    if (mode == 0) {
        func_ov004_021e3e48();
    }
    func_ov004_021e3a0c(0x2c);
    func_ov004_021e3030(0);
    func_ov004_021f5c08();
    func_ov004_021e407c(0);
    func_ov004_021f8be8(0xc);
    func_ov004_021e7958(func_ov004_021f5b94);
}

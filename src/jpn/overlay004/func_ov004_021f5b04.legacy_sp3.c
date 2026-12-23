#include "ov004_wifi.h"

extern u8 data_ov004_022939a8;

void func_ov004_021f5b04(void) {
    int mode;

    data_ov004_022939a8 = 0;
    func_ov004_021f5a40();
    func_ov004_021e76cc(0, &mode);
    if (mode == 0) {
        func_ov004_021e3620(0x31, -1, 0);
    }
    func_ov004_021e38ac(2);
    if (mode == 0) {
        func_ov004_021e3c34();
    }
    func_ov004_021e37f8(0x2c);
    func_ov004_021e2e1c(0);
    func_ov004_021f59a8();
    func_ov004_021e3e68(0);
    func_ov004_021f8988(0xc);
    func_ov004_021e7744(func_ov004_021f5934);
}

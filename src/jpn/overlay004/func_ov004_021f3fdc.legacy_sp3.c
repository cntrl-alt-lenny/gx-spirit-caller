#include "ov004_wifi.h"

extern unsigned short data_ov004_0229398c;
extern unsigned char data_ov004_02293988;

void func_ov004_021f3fdc(void) {
    data_ov004_0229398c = 0;
    data_ov004_02293988 = 0;
    func_ov004_021f3f18();
    func_ov004_021e3620(0x33, -1, 0);
    func_ov004_021e3c34();
    func_ov004_021e38ac(2);
    func_ov004_021e37f8(0x33);
    func_ov004_021e2e1c(0);
    func_ov004_021f7ce8();
    func_ov004_021f7bc8();
    func_ov004_021f8988(0xa);
    func_ov004_021e7744(func_ov004_021f3ebc);
}

#include "ov004_wifi.h"

extern unsigned char data_ov004_02293920;

void func_ov004_021eadd8(void) {
    data_ov004_02293920 = 0;
    func_ov004_021ead3c();
    func_ov004_021e3c54(0x13);
    func_ov004_021e3620(0x3c, -1, 0);
    func_ov004_021e37f8(0x1b);
    func_ov004_021e7744(func_ov004_021eace0);
}

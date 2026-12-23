#include "ov004_wifi.h"

extern unsigned char data_ov004_02293980;
void func_ov004_021f3520(void) {
    data_ov004_02293980 = 0;
    func_ov004_021f3484();
    func_ov004_021e3c34();
    func_ov004_021e37f8(0x26);
    func_ov004_021f8988(0x10);
    func_ov004_021e7744(func_ov004_021f3448);
}

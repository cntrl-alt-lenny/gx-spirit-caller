#include "ov004_wifi.h"

extern unsigned char data_ov004_02293924;

void func_ov004_021eb03c(void) {
    data_ov004_02293924 = 0;
    func_ov004_021eafb8();
    func_ov004_021e37f8(0x21);
    func_ov004_021e7744(func_ov004_021eaf7c);
}

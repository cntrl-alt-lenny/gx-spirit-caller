#include "ov004_wifi.h"

extern unsigned char data_ov004_02293c0c;

void func_ov004_021f60a0(void) {
    data_ov004_02293c0c = 0;
    func_ov004_021f601c();
    func_ov004_021e3a0c(0x2d);
    func_ov004_021e7958(func_ov004_021f5fe0);
}

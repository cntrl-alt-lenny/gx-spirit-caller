#include "ov004_wifi.h"

extern unsigned char data_ov004_022939ac;

void func_ov004_021f5e40(void) {
    data_ov004_022939ac = 0;
    func_ov004_021f5dbc();
    func_ov004_021e37f8(0x2d);
    func_ov004_021e7744(func_ov004_021f5d80);
}

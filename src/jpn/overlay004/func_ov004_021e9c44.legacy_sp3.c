#include "ov004_wifi.h"

extern unsigned char data_ov004_02293910;

void func_ov004_021e9c44(void) {
    if (func_ov004_021feac4(1) != 0) {
        return;
    }
    if (data_ov004_02293910 != 0) {
        func_ov004_021e34b0();
    }
    func_ov004_021fe9e4(3, 1, 1, 8);
    func_ov004_021fe9e4(3, 0, 0x14, 8);
    func_ov004_021e7744(func_ov004_021e9b04);
}

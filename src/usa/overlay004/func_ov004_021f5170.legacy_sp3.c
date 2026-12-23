#include "ov004_wifi.h"

extern unsigned char data_ov004_022939a0;

void func_ov004_021f5170(void) {
    if (func_ov004_021feac4(1) != 0) {
        return;
    }
    if (data_ov004_022939a0 != 0) {
        func_ov004_021e34b0();
    }
    func_ov004_021fe9e4(3, 1, 1, 8);
    func_ov004_021fe9e4(3, 0, 0x14, 8);
    func_ov004_021e7744(func_ov004_021f5010);
}

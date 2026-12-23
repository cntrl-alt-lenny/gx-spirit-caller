#include "ov004_wifi.h"

extern unsigned char data_ov004_022939b4;

void func_ov004_021f6460(void) {
    if (func_ov004_021feac4(1) != 0) {
        return;
    }
    func_ov004_021e34b0();
    if (data_ov004_022939b4 == 0) {
        func_ov004_021fe9e4(3, 1, 1, 8);
    }
    func_ov004_021fe9e4(3, 0, 0x15, 8);
    func_ov004_021e7744(func_ov004_021f6388);
}

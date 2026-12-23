#include "ov004_wifi.h"

extern unsigned char data_ov004_0229397c;

void func_ov004_021f300c(void) {
    if (func_ov004_021feac4(1) != 0) {
        return;
    }
    func_ov004_021e34b0();
    if (data_ov004_0229397c == 0) {
        func_ov004_021fe9e4(3, 1, 1, 8);
    }
    func_ov004_021fe9e4(3, 0, 0x15, 8);
    func_ov004_021e7744(func_ov004_021f2f38);
}

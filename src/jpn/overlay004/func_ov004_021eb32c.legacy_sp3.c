#include "ov004_wifi.h"

extern unsigned char data_ov004_02293928;

void func_ov004_021eb32c(void) {
    func_ov004_021fe9e4(2, 0, 0x15, 8);
    func_ov004_021ff630(0, 0x15);
    if (data_ov004_02293928 != 0) {
        func_ov004_021fe9e4(2, 1, 1, 8);
        func_ov004_021ff630(1, 1);
    }
    func_ov004_021e7744(func_ov004_021eb2e0);
}

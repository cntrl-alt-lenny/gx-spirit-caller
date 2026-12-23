#include "ov004_wifi.h"

extern unsigned char data_ov004_022939b8;

void func_ov004_021f67b0(void) {
    if (func_ov004_021fa5bc() != 0) {
        return;
    }
    if (data_ov004_022939b8 == 1) {
        func_ov004_021e7744(func_ov004_021f6b80);
        return;
    }
    func_ov004_021f8988(0xb);
    func_ov004_021e3424();
    data_ov004_022939b8 = 0;
    func_ov004_021f9ae0(func_ov004_021f68f4);
    func_ov004_021e7744(func_ov004_021f6c50);
}

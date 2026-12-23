#include "ov004_wifi.h"

extern unsigned char data_ov004_022939b0;

void func_ov004_021f6118(void) {
    data_ov004_022939b0++;
    if (data_ov004_022939b0 < 0x78) {
        return;
    }
    func_ov004_021e7744(func_ov004_021f61d8);
}

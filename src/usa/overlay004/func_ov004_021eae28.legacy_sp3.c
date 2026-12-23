#include "ov004_wifi.h"

extern unsigned char data_ov004_02293924;

void func_ov004_021eae28(void) {
    data_ov004_02293924++;
    if (data_ov004_02293924 < 0x78) {
        return;
    }
    func_ov004_021e7744(func_ov004_021eaedc);
}

#include "ov004_wifi.h"

extern unsigned char data_ov004_02293980;

void func_ov004_021f32f8(void) {
    data_ov004_02293980++;
    if (data_ov004_02293980 < 0x78) {
        return;
    }
    func_ov004_021e7744(func_ov004_021f33b8);
}

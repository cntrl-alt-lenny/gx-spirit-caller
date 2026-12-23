#include "ov004_wifi.h"

void func_ov004_021eef80(void)
{
    if (func_ov004_021e7044() != 0) {
        return;
    }
    if (data_ov004_0229395c->outcome == 0) {
        func_ov004_021e7744(func_ov004_021eeed8);
    } else if (data_ov004_0229395c->outcome == 2) {
        func_ov004_021fa638(6, 3, 1, -1, 0);
        func_ov004_021e7744(func_ov004_021eea50);
    } else {
        func_ov004_021fa638(0x47, 2, 1, -1, 0);
        func_ov004_021e7744(func_ov004_021eed2c);
    }
}

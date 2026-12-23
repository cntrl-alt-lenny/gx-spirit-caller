#include "ov004_wifi.h"

void func_ov004_02200420(void) {
    int i;

    data_ov004_02293cb0 = func_ov004_021ff9a0(0x80c, 4);
    MIi_CpuClearFast(0x200, data_ov004_02293cb0, 0x800);
    for (i = 0; i < 2; i++) {
        data_ov004_02293cb0->pools[i] = func_ov004_021fe9f0(0x40, data_ov004_02293cb0->oam[i], 8);
    }
    data_ov004_02293cb0->task = func_ov004_02200b60(1, func_ov004_022003d0, 0, 0xc8);
}

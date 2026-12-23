#include "ov004_wifi.h"

void func_ov004_022001c0(void) {
    int i;

    data_ov004_02293a50 = func_ov004_021ff740(0x80c, 4);
    MIi_CpuClearFast(0x200, data_ov004_02293a50, 0x800);
    for (i = 0; i < 2; i++) {
        data_ov004_02293a50->pools[i] = func_ov004_021fe790(0x40, data_ov004_02293a50->oam[i], 8);
    }
    data_ov004_02293a50->task = func_ov004_02200900(1, func_ov004_02200170, 0, 0xc8);
}

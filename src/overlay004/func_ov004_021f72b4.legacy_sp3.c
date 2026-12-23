#include "ov004_wifi.h"

void func_ov004_021f72b4(void *src) {
    data_ov004_02293c1c = func_ov004_021ff97c(0x608, 4);
    MIi_CpuCopyFast(src, data_ov004_02293c1c->map, 0x600);
    data_ov004_02293c1c->task = func_ov004_02200b60(1, func_ov004_021f71b4, 0, 0x78);
}

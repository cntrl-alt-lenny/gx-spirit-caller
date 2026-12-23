#include "ov004_wifi.h"

void func_ov004_021f7054(void *src) {
    data_ov004_022939bc = func_ov004_021ff71c(0x608, 4);
    MIi_CpuCopyFast(src, data_ov004_022939bc->map, 0x600);
    data_ov004_022939bc->task = func_ov004_02200900(1, func_ov004_021f6f54, 0, 0x78);
}

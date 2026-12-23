#include "ov004_wifi.h"

void func_ov004_021e3de8(UiTask *a, void *arg) {
    DC_FlushRange(data_ov004_02293b14, 0xc0);
    GX_LoadBG1Scr(data_ov004_02293b14, 0, 0xc0);
    func_ov004_02200aac(1, a);
}

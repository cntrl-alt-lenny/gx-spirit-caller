#include "ov004_wifi.h"

extern void *data_ov004_022939d8;

void func_ov004_021f8a74(UiTask *value, void *arg) {
    DC_FlushRange(data_ov004_022939d8, 0x600);
    GXS_LoadBG1Scr(data_ov004_022939d8, 0, 0x600);
    func_ov004_021fdad8(data_ov004_022939d8);
    func_ov004_0220084c(1, value);
}

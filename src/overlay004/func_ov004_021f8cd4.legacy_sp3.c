#include "ov004_wifi.h"

extern void *data_ov004_02293c38;

void func_ov004_021f8cd4(UiTask *value, void *arg) {
    DC_FlushRange(data_ov004_02293c38, 0x600);
    GXS_LoadBG1Scr(data_ov004_02293c38, 0, 0x600);
    func_ov004_021fdd38(data_ov004_02293c38);
    func_ov004_02200aac(1, value);
}

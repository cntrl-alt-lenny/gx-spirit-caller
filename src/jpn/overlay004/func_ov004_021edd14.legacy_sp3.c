#include "ov004_wifi.h"

extern u16 data_ov004_02293950;
extern u8 data_ov004_0229394c;

void func_ov004_021edd14(void) {
    int state;

    data_ov004_02293954 = func_ov004_021ff71c(0x5c, 4);
    func_ov004_021e76cc(&state, 0);
    if (state == 0) {
        data_ov004_0229394c = 0;
        data_ov004_02293950 = 0;
    }
    data_ov004_02293954->visibleCount = func_ov004_021f7a78(&data_ov004_02293954->networks);
    func_ov004_021edbb4();
    func_ov004_021e3c34();
    func_ov004_021e3620(0x34, -1, 0);
    func_ov004_021e38ac(2);
    func_ov004_021edb08();
    func_ov004_021ed984();
    data_ov004_02293954->background = func_ov004_021fef2c(0, 0);
    data_ov004_02293954->task = func_ov004_02200900(1, func_ov004_021ec9d8, 0, 0x6e);
    func_ov004_021ece90();
    func_ov004_021ec984();
    func_ov004_021e7744(func_ov004_021ed928);
}

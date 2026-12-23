#include "ov004_wifi.h"

extern u16 data_ov004_02293bb0;
extern u8 data_ov004_02293bac;

void func_ov004_021edf74(void) {
    int state;

    data_ov004_02293bb4 = func_ov004_021ff97c(0x5c, 4);
    func_ov004_021e78e0(&state, 0);
    if (state == 0) {
        data_ov004_02293bac = 0;
        data_ov004_02293bb0 = 0;
    }
    data_ov004_02293bb4->visibleCount = func_ov004_021f7cd8(&data_ov004_02293bb4->networks);
    func_ov004_021ede14();
    func_ov004_021e3e48();
    func_ov004_021e3834(0x34, -1, 0);
    func_ov004_021e3ac0(2);
    func_ov004_021edd68();
    func_ov004_021edbe4();
    data_ov004_02293bb4->background = func_ov004_021ff18c(0, 0);
    data_ov004_02293bb4->task = func_ov004_02200b60(1, func_ov004_021ecc38, 0, 0x6e);
    func_ov004_021ed0f0();
    func_ov004_021ecbe4();
    func_ov004_021e7958(func_ov004_021edb88);
}

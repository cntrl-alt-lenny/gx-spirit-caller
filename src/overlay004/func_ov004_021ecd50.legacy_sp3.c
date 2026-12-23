#include "ov004_wifi.h"

extern u16 data_ov004_02293bb0;

void func_ov004_021ecd50(UiTask *task, void *arg) {
    int rem;

    func_ov004_021f78b0();
    func_ov004_021e3bb8();
    if (data_ov004_02293bb0 > 4) {
        data_ov004_02293bb0 -= 4;
    } else {
        data_ov004_02293bb0 = 0;
    }
    rem = func_0208bd88(data_ov004_02293bb0, 0x1c);
    if (rem == 0x18) {
        func_ov004_021ed0f0();
        return;
    }
    if (rem > 0x18) {
        data_ov004_02293bb0 += 0x1c - rem;
        rem = 0;
    }
    func_ov004_021ece2c();
    if (rem != 0) {
        return;
    }
    func_ov004_021f78e0(func_0208bde0(data_ov004_02293bb0 * data_ov004_02293bb4->count,
                                      data_ov004_02293bb4->maxScroll));
    func_ov004_021f78c8();
    func_ov004_021ecbe4();
    data_ov004_02293bb4->scrollTask = 0;
    func_ov004_02200aac(0, task);
}

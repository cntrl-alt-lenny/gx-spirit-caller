#include "ov004_wifi.h"

extern unsigned short data_ov004_02293bb0;

void func_ov004_021eccb0(UiTask *a, void *arg) {
    int rem;

    func_ov004_021f78b0();
    func_ov004_021e3bb8();
    data_ov004_02293bb0 += 4;
    rem = func_0208bd88(data_ov004_02293bb0, 0x1c);
    if (rem >= 4) {
        func_ov004_021ece2c();
        return;
    }
    data_ov004_02293bb0 -= rem;
    func_ov004_021ed0f0();
    func_ov004_021f78e0(func_0208bde0(data_ov004_02293bb0 * data_ov004_02293bb4->count, data_ov004_02293bb4->maxScroll));
    func_ov004_021f78c8();
    func_ov004_021ecbe4();
    data_ov004_02293bb4->scrollTask = 0;
    func_ov004_02200aac(0, a);
}

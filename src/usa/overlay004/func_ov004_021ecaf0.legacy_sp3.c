#include "ov004_wifi.h"

extern u16 data_ov004_02293950;

void func_ov004_021ecaf0(UiTask *task, void *arg) {
    int rem;

    func_ov004_021f7650();
    func_ov004_021e39a4();
    if (data_ov004_02293950 > 4) {
        data_ov004_02293950 -= 4;
    } else {
        data_ov004_02293950 = 0;
    }
    rem = func_0208bca0(data_ov004_02293950, 0x1c);
    if (rem == 0x18) {
        func_ov004_021ece90();
        return;
    }
    if (rem > 0x18) {
        data_ov004_02293950 += 0x1c - rem;
        rem = 0;
    }
    func_ov004_021ecbcc();
    if (rem != 0) {
        return;
    }
    func_ov004_021f7680(func_0208bcf8(data_ov004_02293950 * data_ov004_02293954->count,
                                      data_ov004_02293954->maxScroll));
    func_ov004_021f7668();
    func_ov004_021ec984();
    data_ov004_02293954->scrollTask = 0;
    func_ov004_0220084c(0, task);
}

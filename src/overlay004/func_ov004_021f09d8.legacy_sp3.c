#include "ov004_wifi.h"

void func_ov004_021f09d8(UiTask *task, void *arg) {
    int rem;

    func_ov004_021f78b0();
    func_ov004_021e3bb8();
    data_ov004_02293bd0 += 6;
    rem = func_0208bd88(data_ov004_02293bd0, 29);
    if (rem >= 6) {
        func_ov004_021f0e64();
        return;
    }
    data_ov004_02293bd0 -= rem;
    func_ov004_021f1728();
    func_ov004_021f78e0(data_ov004_02293bd0 * 55 / 145);
    func_ov004_021f78c8();
    func_ov004_021f0790();
    data_ov004_02293bd4->scrollTask = 0;
    func_ov004_02200aac(0, task);
}

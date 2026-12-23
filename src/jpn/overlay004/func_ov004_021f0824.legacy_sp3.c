#include "ov004_wifi.h"

void func_ov004_021f0824(UiTask *task, void *arg) {
    int rem;

    func_ov004_021f7650();
    func_ov004_021e39a4();
    if (data_ov004_02293970 > 6) {
        data_ov004_02293970 -= 6;
    } else {
        data_ov004_02293970 = 0;
    }
    rem = func_0208bca0(data_ov004_02293970, 0x1d);
    if (rem == 0x17) {
        func_ov004_021f14c8();
        return;
    }
    if (rem > 0x17) {
        data_ov004_02293970 += 0x1d - rem;
        rem = 0;
    }
    func_ov004_021f0c04();
    if (rem != 0) {
        return;
    }
    func_ov004_021f7680(data_ov004_02293970 * 0x37 / 0x91);
    func_ov004_021f7668();
    func_ov004_021f0530();
    data_ov004_02293974->scrollTask = 0;
    func_ov004_0220084c(0, task);
}

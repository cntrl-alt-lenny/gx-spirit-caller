#include "ov004_wifi.h"

void func_ov004_021f0778(UiTask *task, void *arg) {
    int rem;

    func_ov004_021f7650();
    func_ov004_021e39a4();
    data_ov004_02293970 += 6;
    rem = func_0208bca0(data_ov004_02293970, 29);
    if (rem >= 6) {
        func_ov004_021f0c04();
        return;
    }
    data_ov004_02293970 -= rem;
    func_ov004_021f14c8();
    func_ov004_021f7680(data_ov004_02293970 * 55 / 145);
    func_ov004_021f7668();
    func_ov004_021f0530();
    data_ov004_02293974->scrollTask = 0;
    func_ov004_0220084c(0, task);
}

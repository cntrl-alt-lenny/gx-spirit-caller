#include "ov004_wifi.h"

extern UiTask *data_ov004_02293944;

void func_ov004_021ec01c(void) {
    UiTask *task;

    func_ov004_021e340c();
    task = data_ov004_02293944;
    if (task != 0) {
        func_ov004_02200840(1, task);
    }
    func_ov004_021fe848(8);
    func_ov004_021e7744(func_ov004_021ebfac);
}

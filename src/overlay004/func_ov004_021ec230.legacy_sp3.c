#include "ov004_wifi.h"

extern UiTask *data_ov004_02293ba4;

void func_ov004_021ec230(void) {
    UiTask *task;

    func_ov004_021e3620();
    task = data_ov004_02293ba4;
    if (task != 0) {
        func_ov004_02200aa0(1, task);
    }
    func_ov004_021feaa8(8);
    func_ov004_021e7958(func_ov004_021ec1c0);
}

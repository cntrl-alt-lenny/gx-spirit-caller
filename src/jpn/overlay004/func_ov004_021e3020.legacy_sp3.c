#include "ov004_wifi.h"

void func_ov004_021e3020(UiTask *value, void *arg) {
    int i;

    func_ov004_0220084c(0, value);
    if (data_ov004_02293868->task != 0) {
        func_ov004_0220084c(0, data_ov004_02293868->task);
    }
    for (i = 0; i < 2; i++) {
        if (data_ov004_02293868->buttons[i] != 0) {
            func_ov004_021fe224(data_ov004_02293868->buttons[i]);
        }
    }
    func_ov004_021fe224(data_ov004_02293868->frame);
    func_ov004_021ff6cc(&data_ov004_02293868);
}

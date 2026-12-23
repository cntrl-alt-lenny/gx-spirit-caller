#include "ov004_wifi.h"

void func_ov004_021e3234(UiTask *value, void *arg) {
    int i;

    func_ov004_02200aac(0, value);
    if (data_ov004_02293ac8->task != 0) {
        func_ov004_02200aac(0, data_ov004_02293ac8->task);
    }
    for (i = 0; i < 2; i++) {
        if (data_ov004_02293ac8->buttons[i] != 0) {
            func_ov004_021fe484(data_ov004_02293ac8->buttons[i]);
        }
    }
    func_ov004_021fe484(data_ov004_02293ac8->frame);
    func_ov004_021ff92c(&data_ov004_02293ac8);
}

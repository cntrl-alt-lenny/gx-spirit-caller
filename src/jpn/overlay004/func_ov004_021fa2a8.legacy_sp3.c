#include "ov004_wifi.h"

void func_ov004_021fa2a8(UiTask *task, void *arg) {
    data_ov004_022939e4->selected = -1;
    data_ov004_022939e4->timer++;
    if (data_ov004_022939e4->timer < 0x78) {
        return;
    }
    func_ov004_0220084c(0, task);
    data_ov004_022939e4->task = func_ov004_02200900(1, func_ov004_021f9f60, 0, 0x78);
}

#include "ov004_wifi.h"

void func_ov004_021fa508(UiTask *task, void *arg) {
    data_ov004_02293c44->selected = -1;
    data_ov004_02293c44->timer++;
    if (data_ov004_02293c44->timer < 0x78) {
        return;
    }
    func_ov004_02200aac(0, task);
    data_ov004_02293c44->task = func_ov004_02200b60(1, func_ov004_021fa1c0, 0, 0x78);
}

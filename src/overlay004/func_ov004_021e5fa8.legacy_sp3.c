#include "ov004_wifi.h"

void func_ov004_021e5fa8(UiTask *task, void *arg)
{
    int i;

    func_ov004_02200aac(0, task);
    for (i = 0; i < 4; i++) {
        func_ov004_021fe484(data_ov004_02293b20->rows[i]);
        func_ov004_021ff314(data_ov004_02293b20->canvases[i]);
    }
    for (i = 0; i < 2; i++) {
        func_ov004_021fe484(data_ov004_02293b20->wideKeys[i]);
    }
    for (i = 0; i < 2; i++) {
        func_ov004_02200310(data_ov004_02293b20->smallKeys[i]);
    }
    for (i = 0; i < 10; i++) {
        func_ov004_02200310(data_ov004_02293b20->digits[i]);
    }
    func_ov004_021ff92c(&data_ov004_02293b20);
}

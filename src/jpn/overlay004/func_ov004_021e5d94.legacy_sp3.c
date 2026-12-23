#include "ov004_wifi.h"

void func_ov004_021e5d94(UiTask *task, void *arg)
{
    int i;

    func_ov004_0220084c(0, task);
    for (i = 0; i < 4; i++) {
        func_ov004_021fe224(data_ov004_022938c0->rows[i]);
        func_ov004_021ff0b4(data_ov004_022938c0->canvases[i]);
    }
    for (i = 0; i < 2; i++) {
        func_ov004_021fe224(data_ov004_022938c0->wideKeys[i]);
    }
    for (i = 0; i < 2; i++) {
        func_ov004_022000b0(data_ov004_022938c0->smallKeys[i]);
    }
    for (i = 0; i < 10; i++) {
        func_ov004_022000b0(data_ov004_022938c0->digits[i]);
    }
    func_ov004_021ff6cc(&data_ov004_022938c0);
}

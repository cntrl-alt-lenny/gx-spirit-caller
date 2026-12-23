#include "ov004_wifi.h"

extern const UiPoint data_ov004_022098fc[];

void func_ov004_021f90f8(UiTask *task, void *arg)
{
    int x;
    int y;

    func_ov004_021fe178(data_ov004_02293c3c->sprites[4], 0, &x, &y);
    x -= 8;
    if (x > data_ov004_022098fc[3].x) {
        func_ov004_021fe224(data_ov004_02293c3c->sprites[4], -1, x, data_ov004_022098fc[4].y);
    } else {
        x = data_ov004_022098fc[3].x;
        func_ov004_021fe224(data_ov004_02293c3c->sprites[4], -1, x, data_ov004_022098fc[4].y);
        func_ov004_02200acc(task, func_ov004_021f9020);
    }
}

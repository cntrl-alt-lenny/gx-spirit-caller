#include "ov004_wifi.h"

extern const UiPoint data_ov004_02209320[];

void func_ov004_021e6f64(UiTask *task, void *arg)
{
    int x;
    int y;

    func_ov004_021fe178(data_ov004_02293b20->wideKeys[0], 0, &x, &y);
    y -= 0xc;
    if (y > data_ov004_02209320[0].y) {
        func_ov004_021e6508(4, y);
        return;
    }
    func_ov004_021e6508(4, data_ov004_02209320[0].y);
    func_ov004_021e63a0();
    func_ov004_02200acc(task, func_ov004_021e6f44);
}

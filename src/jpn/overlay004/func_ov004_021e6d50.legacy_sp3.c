#include "ov004_wifi.h"

extern const UiPoint data_ov004_022090c0[];

void func_ov004_021e6d50(UiTask *task, void *arg)
{
    int x;
    int y;

    func_ov004_021fdf18(data_ov004_022938c0->wideKeys[0], 0, &x, &y);
    y -= 0xc;
    if (y > data_ov004_022090c0[0].y) {
        func_ov004_021e62f4(4, y);
        return;
    }
    func_ov004_021e62f4(4, data_ov004_022090c0[0].y);
    func_ov004_021e618c();
    func_ov004_0220086c(task, func_ov004_021e6d30);
}

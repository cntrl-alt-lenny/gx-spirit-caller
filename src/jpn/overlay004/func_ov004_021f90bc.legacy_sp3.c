#include "ov004_wifi.h"

extern const UiPoint data_ov004_0220969c[];

void func_ov004_021f90bc(UiTask *task, void *arg)
{
    int x;
    int y;

    func_ov004_021fdf18(data_ov004_022939dc->sprites[4], 0, &x, &y);
    x += 8;
    if (x < data_ov004_0220969c[4].x || x > 0x100) {
        func_ov004_021fdfc4(data_ov004_022939dc->sprites[4], -1, x, data_ov004_0220969c[4].y);
    } else {
        x = data_ov004_0220969c[4].x;
        func_ov004_021fdfc4(data_ov004_022939dc->sprites[4], -1, x, data_ov004_0220969c[4].y);
        func_ov004_0220086c(task, func_ov004_021f908c);
    }
}

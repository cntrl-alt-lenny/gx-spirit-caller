#include "ov004_wifi.h"

void func_ov004_021f9ed0(UiTask *task, void *arg)
{
    int x;
    int y;

    func_ov004_021fdf18(data_ov004_022939e4->panel, 0, &x, &y);
    y += 0xc;
    func_ov004_021fa0f4(y);
    if (y < 0xc0) {
        return;
    }
    if (data_ov004_022939e4->dims) {
        func_ov004_0220086c(task, func_ov004_021f9e74);
    } else {
        func_ov004_0220086c(task, func_ov004_021f9dc0);
    }
}

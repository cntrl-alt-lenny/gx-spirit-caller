#include "ov004_wifi.h"

void func_ov004_021fa130(UiTask *task, void *arg)
{
    int x;
    int y;

    func_ov004_021fe178(data_ov004_02293c44->panel, 0, &x, &y);
    y += 0xc;
    func_ov004_021fa354(y);
    if (y < 0xc0) {
        return;
    }
    if (data_ov004_02293c44->closed) {
        func_ov004_02200acc(task, func_ov004_021fa0d4);
    } else {
        func_ov004_02200acc(task, func_ov004_021fa020);
    }
}

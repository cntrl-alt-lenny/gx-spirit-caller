#include "ov004_wifi.h"

extern const UiPoint data_ov004_0220969c[];

void func_ov004_021f8b3c(UiTask *task, void *arg)
{
    int x;
    int y;
    int i;
    int j;

    func_ov004_021fdf18(data_ov004_022939dc->sprites[0], 0, &x, &y);
    x -= 8;
    for (i = 0; i < 5; i++) {
        func_ov004_021fdfc4(data_ov004_022939dc->sprites[i], -1, x, data_ov004_0220969c[i].y);
    }
    if (x > 0x1d6 || x < 0x100) {
        return;
    }
    func_ov004_0220084c(0, task);
    for (j = 0; j < 5; j++) {
        func_ov004_021fe224(data_ov004_022939dc->sprites[j]);
    }
    func_ov004_021ff6cc(&data_ov004_022939dc);
}

#include "ov004_wifi.h"

void func_ov004_021e55f4(struct UiTask *task, void *arg) {
    int x;
    int y;

    func_ov004_021fdf18(data_ov004_022938bc->buttons[0], 0, &x, &y);
    y -= 0xc;
    if (y > data_ov004_02208de4[0].y) {
        func_ov004_021e4964(data_ov004_022938bc->layout, 4, y);
    } else {
        func_ov004_021e4964(data_ov004_022938bc->layout, 4, data_ov004_02208de4[0].y);
        func_ov004_021e4720();
        func_ov004_0220086c(task, func_ov004_021e55d4);
    }
}

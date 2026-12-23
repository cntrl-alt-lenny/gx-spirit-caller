#include "ov004_wifi.h"

void func_ov004_021e5808(struct UiTask *task, void *arg) {
    int x;
    int y;

    func_ov004_021fe178(data_ov004_02293b1c->buttons[0], 0, &x, &y);
    y -= 0xc;
    if (y > data_ov004_02209044[0].y) {
        func_ov004_021e4b78(data_ov004_02293b1c->layout, 4, y);
    } else {
        func_ov004_021e4b78(data_ov004_02293b1c->layout, 4, data_ov004_02209044[0].y);
        func_ov004_021e4934();
        func_ov004_02200acc(task, func_ov004_021e57e8);
    }
}

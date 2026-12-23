#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiPointColumn data_ov004_0220977e[];

void func_ov004_021fa478(UiTask *task, void *arg) {
    int x, y;

    func_ov004_021fdf18(data_ov004_022939e4->panel, 0, &x, &y);
    y -= 0xc;
    if (y > data_ov004_0220977e[data_ov004_022939e4->layout][0]) {
        func_ov004_021fa0f4(y);
        return;
    }
    func_ov004_021fa0f4(data_ov004_0220977e[data_ov004_022939e4->layout][0]);
    if (data_ov004_022939e4->layout == 5) {
        data_ov004_022939e4->task = func_ov004_02200900(0, func_ov004_021fa2a8, 0, 0x78);
    } else {
        data_ov004_022939e4->task = func_ov004_02200900(0, func_ov004_021fa320, 0, 0x78);
    }
    func_ov004_0220084c(1, task);
}

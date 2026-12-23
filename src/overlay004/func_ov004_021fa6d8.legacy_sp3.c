#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiPointColumn data_ov004_022099de[];

void func_ov004_021fa6d8(UiTask *task, void *arg) {
    int x, y;

    func_ov004_021fe178(data_ov004_02293c44->panel, 0, &x, &y);
    y -= 0xc;
    if (y > data_ov004_022099de[data_ov004_02293c44->layout][0]) {
        func_ov004_021fa354(y);
        return;
    }
    func_ov004_021fa354(data_ov004_022099de[data_ov004_02293c44->layout][0]);
    if (data_ov004_02293c44->layout == 5) {
        data_ov004_02293c44->task = func_ov004_02200b60(0, func_ov004_021fa508, 0, 0x78);
    } else {
        data_ov004_02293c44->task = func_ov004_02200b60(0, func_ov004_021fa580, 0, 0x78);
    }
    func_ov004_02200aac(1, task);
}

#include "ov004_wifi.h"

extern const UiPoint data_ov004_0220969c[];

void func_ov004_021f9418(UiTask *task, void *arg) {
    int x;
    int y;
    int i;

    func_ov004_021fdf18(data_ov004_022939dc->sprites[0], 0, &x, &y);
    x += 8;
    if (x < data_ov004_0220969c[0].x || x > 0x100) {
        for (i = 0; i < 5; i++) {
            func_ov004_021fdfc4(data_ov004_022939dc->sprites[i], -1, x, data_ov004_0220969c[i].y);
        }
        return;
    }
    x = data_ov004_0220969c[0].x;
    for (i = 0; i < 5; i++) {
        func_ov004_021fdfc4(data_ov004_022939dc->sprites[i], -1, x, data_ov004_0220969c[i].y);
    }
    func_ov004_0220086c(task, func_ov004_021f9334);
}

#include "ov004_wifi.h"

void func_ov004_021e309c(UiTask *obj, void *arg) {
    int x;
    int y;

    func_ov004_021fdf18(data_ov004_02293868->frame, 0, &x, &y);
    y += 4;
    func_ov004_021e3360(y);
    if (y >= 0xc0) {
        func_ov004_0220086c(obj, func_ov004_021e3020);
    }
}

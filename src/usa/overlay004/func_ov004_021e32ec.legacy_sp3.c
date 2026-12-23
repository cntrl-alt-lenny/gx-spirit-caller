#include "ov004_wifi.h"

extern const UiPoint data_ov004_02208d08;

void func_ov004_021e32ec(UiTask *obj, void *arg) {
    int a;
    int b;

    func_ov004_021fdf18(data_ov004_02293868->frame, 0, &a, &b);
    b -= 4;
    func_ov004_021e3360(b);
    if (b > data_ov004_02208d08.y) {
        return;
    }
    func_ov004_021e3360(data_ov004_02208d08.y);
    func_ov004_0220086c(obj, func_ov004_021e3290);
}

#include "ov004_wifi.h"

void func_ov004_021e32b0(UiTask *obj, void *arg) {
    int x;
    int y;

    func_ov004_021fe178(data_ov004_02293ac8->frame, 0, &x, &y);
    y += 4;
    func_ov004_021e3574(y);
    if (y >= 0xc0) {
        func_ov004_02200acc(obj, func_ov004_021e3234);
    }
}

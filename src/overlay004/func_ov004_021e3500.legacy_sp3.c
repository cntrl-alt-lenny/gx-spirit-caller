#include "ov004_wifi.h"

extern const UiPoint data_ov004_02208f68;

void func_ov004_021e3500(UiTask *obj, void *arg) {
    int a;
    int b;

    func_ov004_021fe178(data_ov004_02293ac8->frame, 0, &a, &b);
    b -= 4;
    func_ov004_021e3574(b);
    if (b > data_ov004_02208f68.y) {
        return;
    }
    func_ov004_021e3574(data_ov004_02208f68.y);
    func_ov004_02200acc(obj, func_ov004_021e34a4);
}

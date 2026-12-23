#include "ov004_wifi.h"

void func_ov004_021fa1c0(UiTask *obj, void *arg) {
    data_ov004_02293c44->step++;
    if (data_ov004_02293c44->step < 8) {
        return;
    }
    func_ov004_02200acc(obj, func_ov004_021fa130);
}

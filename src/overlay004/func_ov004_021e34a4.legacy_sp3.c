#include "ov004_wifi.h"

void func_ov004_021e34a4(UiTask *obj, void *arg) {
    data_ov004_02293ac8->result = -1;
    data_ov004_02293ac8->frames++;
    if (data_ov004_02293ac8->frames < 4) {
        return;
    }
    data_ov004_02293ac8->frames = 0;
    func_ov004_02200acc(obj, func_ov004_021e3314);
}

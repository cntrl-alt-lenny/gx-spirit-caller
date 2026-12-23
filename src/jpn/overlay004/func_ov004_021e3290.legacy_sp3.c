#include "ov004_wifi.h"

void func_ov004_021e3290(UiTask *obj, void *arg) {
    data_ov004_02293868->result = -1;
    data_ov004_02293868->frames++;
    if (data_ov004_02293868->frames < 4) {
        return;
    }
    data_ov004_02293868->frames = 0;
    func_ov004_0220086c(obj, func_ov004_021e3100);
}

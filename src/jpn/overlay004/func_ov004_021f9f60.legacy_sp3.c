#include "ov004_wifi.h"

void func_ov004_021f9f60(UiTask *obj, void *arg) {
    data_ov004_022939e4->step++;
    if (data_ov004_022939e4->step < 8) {
        return;
    }
    func_ov004_0220086c(obj, func_ov004_021f9ed0);
}

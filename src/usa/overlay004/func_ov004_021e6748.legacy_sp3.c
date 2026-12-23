#include "ov004_wifi.h"

void func_ov004_021e6748(int index) {
    if (index == data_ov004_022938c0->lit) {
        return;
    }
    func_ov004_021e6218(index, 1);
    func_ov004_021e6218(data_ov004_022938c0->lit, 0);
    data_ov004_022938c0->lit = index;
}

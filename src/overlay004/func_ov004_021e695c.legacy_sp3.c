#include "ov004_wifi.h"

void func_ov004_021e695c(int index) {
    if (index == data_ov004_02293b20->lit) {
        return;
    }
    func_ov004_021e642c(index, 1);
    func_ov004_021e642c(data_ov004_02293b20->lit, 0);
    data_ov004_02293b20->lit = index;
}

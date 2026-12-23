#include "ov004_wifi.h"

void func_ov004_021e4e3c(int a) {
    if (a == data_ov004_022938bc->litKey) {
        return;
    }
    func_ov004_021e47fc(a, 1);
    func_ov004_021e47fc(data_ov004_022938bc->litKey, 0);
    data_ov004_022938bc->litKey = a;
}

#include "ov004_wifi.h"

void func_ov004_021e5050(int a) {
    if (a == data_ov004_02293b1c->litKey) {
        return;
    }
    func_ov004_021e4a10(a, 1);
    func_ov004_021e4a10(data_ov004_02293b1c->litKey, 0);
    data_ov004_02293b1c->litKey = a;
}

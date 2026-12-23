#include "ov004_wifi.h"

extern unsigned char data_ov004_022939a0;

void func_ov004_021f5208(void) {
    switch (func_ov004_021e349c()) {
    case 0:
        func_ov004_021f8988(7);
        break;
    case 1:
        func_ov004_021f8988(6);
        func_ov004_021f4eb8();
        data_ov004_022939a0 = 1;
        break;
    default:
        return;
    }
    func_ov004_021e7744(func_ov004_021f51e0);
}

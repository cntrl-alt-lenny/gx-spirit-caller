#include "ov004_wifi.h"

extern unsigned char data_ov004_02293934;

void func_ov004_021eb660(void) {
    func_ov004_021eb65c();
    func_ov004_021eb658();
    switch (func_ov004_021fa5d8()) {
    case 0:
        data_ov004_02293934 = 0;
        func_ov004_021f8988(7);
        break;
    case 1:
        data_ov004_02293934 = 1;
        func_ov004_021f8988(0xe);
        break;
    default:
        return;
    }
    func_ov004_021e80cc(0);
    func_ov004_021fa5ec();
    func_ov004_021e7744(func_ov004_021eb5f0);
}

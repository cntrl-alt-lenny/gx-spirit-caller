#include "ov004_wifi.h"

void func_ov004_021ed3c8(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (data_ov004_02293bb4->confirmed != 0) {
        func_ov004_021e36c4();
    } else {
        func_ov004_021e3620();
    }
    func_ov004_021fec44(3, 1, 1, 8);
    func_ov004_021fec44(3, 0, 0x1d, 8);
    func_ov004_021e7958(func_ov004_021ed1a4);
}

#include "ov004_wifi.h"

void func_ov004_021f5934(void) {
    int value;

    func_ov004_021fe9e4(2, 0, 0x15, 8);
    func_ov004_021ff630(0, 0x15);
    func_ov004_021e76cc(0, &value);
    if (value == 0) {
        func_ov004_021fe9e4(2, 1, 1, 8);
        func_ov004_021ff630(1, 1);
    }
    func_ov004_021e7744(func_ov004_021f58f0);
}

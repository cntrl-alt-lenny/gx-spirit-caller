#include "ov004_wifi.h"

void func_ov004_021f5b94(void) {
    int value;

    func_ov004_021fec44(2, 0, 0x15, 8);
    func_ov004_021ff890(0, 0x15);
    func_ov004_021e78e0(0, &value);
    if (value == 0) {
        func_ov004_021fec44(2, 1, 1, 8);
        func_ov004_021ff890(1, 1);
    }
    func_ov004_021e7958(func_ov004_021f5b50);
}

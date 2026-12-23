#include "ov004_wifi.h"

extern unsigned char data_ov004_02293b7c;

void func_ov004_021ea4c8(void) {
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    if (func_ov004_021e82f8() == 0) {
        return;
    }
    func_ov004_021e4030();
    func_ov004_021e2ff0();
    func_ov004_021feff8(0);
    func_ov004_021ff834(0, 0x15);
    func_ov004_021e7944(0, 1);
    if (data_ov004_02293b7c == 0) {
        func_ov004_021e7958(func_ov004_021eb64c);
    } else if (data_ov004_02293b7c == 2) {
        func_ov004_021e7958(func_ov004_021eb250);
    } else {
        func_ov004_021e7958(func_ov004_021ea980);
    }
}

#include "ov004_wifi.h"

extern unsigned char data_ov004_02293b80;
extern void func_ov004_021ea344(void);
extern void func_ov004_021eac30(void);

void func_ov004_021eac58(void) {
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    if (data_ov004_02293b80 == 0) {
        if (func_ov004_021fed24(1) != 0) {
            return;
        }
    }
    if (func_ov004_021e3650() == 0) {
        return;
    }
    func_ov004_021feff8(0);
    if (data_ov004_02293b80 == 0) {
        func_ov004_021e37f0();
        func_ov004_021ff834(1, 1);
    }
    func_ov004_021ff834(0, 0x15);
    if (data_ov004_02293b80 == 0) {
        func_ov004_021e7944(0, 1);
        func_ov004_021e7958(func_ov004_021ea344);
    } else {
        func_ov004_021e7944(0, 1);
        func_ov004_021e7958(func_ov004_021eac30);
    }
}

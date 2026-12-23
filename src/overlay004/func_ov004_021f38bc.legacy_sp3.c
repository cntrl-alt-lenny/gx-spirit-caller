#include "ov004_wifi.h"

extern unsigned char data_ov004_02293be4;
extern void func_ov004_021e2ff0(void);
extern void func_ov004_021e857c(void);
extern void func_ov004_021f2fe4(void);
extern void func_ov004_021f5860(void);

void func_ov004_021f38bc(void) {
    if (func_ov004_021fed24(0)) {
        return;
    }
    if (data_ov004_02293be4 == 0) {
        if (func_ov004_021fed24(1)) {
            return;
        }
    }
    if (!func_ov004_021e3650()) {
        return;
    }
    func_ov004_021e2ff0();
    func_ov004_021feff8(0);
    if (data_ov004_02293be4 == 0) {
        func_ov004_021e37f0();
        func_ov004_021ff834(1, 1);
    }
    func_ov004_021ff834(0, 0x15);
    if (data_ov004_02293be4 == 0) {
        func_ov004_021e857c();
        func_ov004_021e7944(2, 1);
        func_ov004_021e7958(func_ov004_021f5860);
    } else {
        func_ov004_021e7944(0, 0);
        func_ov004_021e7958(func_ov004_021f2fe4);
    }
}

#include "ov004_wifi.h"

extern u8 data_ov004_02293b90;
extern u8 data_ov004_02293b94;

void func_ov004_021eb6a4(void) {
    if (data_ov004_02293b90 != 0 || data_ov004_02293b94 == 0) {
        if (func_ov004_021e82f8() == 0) {
            return;
        }
    }
    func_ov004_021feff8(0);
    func_ov004_021ff834(0, 0x15);
    if (data_ov004_02293b94 == 0) {
        func_ov004_021e37f0();
        func_ov004_021ff834(1, 1);
    }
    func_ov004_021e7944(0, 1);
    if (data_ov004_02293b90 != 0) {
        func_ov004_021e7958(func_ov004_021eb64c);
        return;
    }
    if (data_ov004_02293b94 == 0) {
        func_ov004_021ff834(1, 1);
        func_ov004_021e7958(func_ov004_021ea344);
        return;
    }
    func_ov004_021e7958(func_ov004_021ea6d8);
}

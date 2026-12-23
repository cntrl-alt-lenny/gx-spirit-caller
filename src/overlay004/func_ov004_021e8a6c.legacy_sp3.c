#include "ov004_wifi.h"

extern u8 data_ov004_02293b60;
extern void *data_ov004_02293b64;

void func_ov004_021e8a6c(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    func_ov004_021e3bb8();
    func_ov004_021e37f0();
    func_ov004_021fdd38(data_ov004_02293b64);
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x14);
    switch (data_ov004_02293b60) {
    case 0:
        func_ov004_021e7944(1, 0);
        func_ov004_021e7958(func_ov004_021f50b0);
        break;
    case 1:
        func_ov004_021e7944(0, 0);
        func_ov004_021e7958(func_ov004_021ea344);
        break;
    }
}

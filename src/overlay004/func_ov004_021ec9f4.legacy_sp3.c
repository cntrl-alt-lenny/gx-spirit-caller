#include "ov004_wifi.h"

extern unsigned short data_ov004_02293bb0;

void func_ov004_021ec9f4(void) {
    if (data_ov004_02293bb0 == 0) {
        if (data_ov004_02293bb4->refused != 0) {
            return;
        }
        func_ov004_021f8be8(9);
        data_ov004_02293bb4->refused = 1;
    } else {
        func_ov004_021f8be8(0x13);
        data_ov004_02293bb4->scrollTask = func_ov004_02200b60(0, func_ov004_021ecd50, 0, 0x78);
    }
}

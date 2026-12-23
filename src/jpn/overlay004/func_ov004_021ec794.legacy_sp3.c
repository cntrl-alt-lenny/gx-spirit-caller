#include "ov004_wifi.h"

extern unsigned short data_ov004_02293950;

void func_ov004_021ec794(void) {
    if (data_ov004_02293950 == 0) {
        if (data_ov004_02293954->refused != 0) {
            return;
        }
        func_ov004_021f8988(9);
        data_ov004_02293954->refused = 1;
    } else {
        func_ov004_021f8988(0x13);
        data_ov004_02293954->scrollTask = func_ov004_02200900(0, func_ov004_021ecaf0, 0, 0x78);
    }
}

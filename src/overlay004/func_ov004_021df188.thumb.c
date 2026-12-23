#pragma thumb on
#include "ov004_warp.h"
/* Stops the set-up and waits for its thread, then shuts the driver down. */
int func_ov004_021df188(void) {
    int step;
    int result;
    if (data_ov004_022925f4 != 0) {
        step = data_ov004_022925c8;
        data_ov004_022925a0 = 1;
        while (data_ov004_022925c8 >= 1 && data_ov004_022925c8 <= 5) func_02091768(100);
        func_02091768(500);
        while (OS_IsThreadTerminated(&data_ov004_022926c8) == 0) {
            OS_WakeupThreadDirect(&data_ov004_022926c8);
            OS_JoinThread(&data_ov004_022926c8);
        }
        if (data_ov004_022925c0 != 0) {
            data_ov004_0229259c(data_ov004_022925c0);
            data_ov004_022925c0 = 0;
        }
        data_ov004_022925f4 = 0;
        if (step != data_ov004_022925c8) func_ov004_021df114();
    }
    if (data_ov004_02292604 > 0) {
        result = func_ov004_021e2490();
        data_ov004_02292604 = 0;
        return result;
    }
    return -10;
}

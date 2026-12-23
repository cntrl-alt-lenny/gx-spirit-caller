#pragma thumb on
#include "ov004_warp.h"
/* Starts the driver, then the set-up in a thread of its own. */
int func_ov004_021df240(int priority, int count, void (*report)(WarpStatus *status), void *(*alloc)(int size), void (*release)(void *p), int stackSize) {
    int result;
    if (data_ov004_022925c8 >= 1 && data_ov004_022925c8 <= 5) return -10;
    data_ov004_0220a34c = count;
    data_ov004_022925c8 = 7;
    data_ov004_0229260c = report;
    data_ov004_02292594 = alloc;
    data_ov004_0229259c = release;
    data_ov004_0220a344 = stackSize;
    result = func_ov004_021e24f0(count);
    data_ov004_02292604 = 1;
    if (result < 0) {
        data_ov004_02292608 = result;
        return result;
    }
    data_ov004_022925c0 = data_ov004_02292594(data_ov004_0220a344);
    if (data_ov004_022925c0 == 0) {
        data_ov004_02292608 = -1;
        return data_ov004_02292608;
    }
    if (OS_IsThreadAvailable() != 1) {
        data_ov004_02292608 = -9;
        return data_ov004_02292608;
    }
    OS_CreateThread(&data_ov004_022926c8, func_ov004_021e0fb4, 0, data_ov004_022925c0 + (data_ov004_0220a344 & ~7), data_ov004_0220a344, priority);
    data_ov004_022925c8 = 1;
    data_ov004_0220a348 = func_ov004_021df42c() + 60000;
    data_ov004_022925a0 = 0;
    __builtin__clear(&data_ov004_02292788, sizeof(data_ov004_02292788));
    func_ov004_021df114();
    OS_WakeupThreadDirect(&data_ov004_022926c8);
    data_ov004_022925f4 = 1;
    return 1;
}

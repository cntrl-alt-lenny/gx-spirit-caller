#pragma thumb on
#include "ov004_warp.h"
/* Starts the driver, then the set-up in a thread of its own. */
int func_ov004_021df02c(int priority, int count, void (*report)(WarpStatus *status), void *(*alloc)(int size), void (*release)(void *p), int stackSize) {
    int result;
    if (data_ov004_02292368 >= 1 && data_ov004_02292368 <= 5) return -10;
    data_ov004_0220a0ec = count;
    data_ov004_02292368 = 7;
    data_ov004_022923ac = report;
    data_ov004_02292334 = alloc;
    data_ov004_0229233c = release;
    data_ov004_0220a0e4 = stackSize;
    result = func_ov004_021e22dc(count);
    data_ov004_022923a4 = 1;
    if (result < 0) {
        data_ov004_022923a8 = result;
        return result;
    }
    data_ov004_02292360 = data_ov004_02292334(data_ov004_0220a0e4);
    if (data_ov004_02292360 == 0) {
        data_ov004_022923a8 = -1;
        return data_ov004_022923a8;
    }
    if (OS_IsThreadAvailable() != 1) {
        data_ov004_022923a8 = -9;
        return data_ov004_022923a8;
    }
    OS_CreateThread(&data_ov004_02292468, func_ov004_021e0da0, 0, data_ov004_02292360 + (data_ov004_0220a0e4 & ~7), data_ov004_0220a0e4, priority);
    data_ov004_02292368 = 1;
    data_ov004_0220a0e8 = func_ov004_021df218() + 60000;
    data_ov004_02292340 = 0;
    __builtin__clear(&data_ov004_02292528, sizeof(data_ov004_02292528));
    func_ov004_021def00();
    OS_WakeupThreadDirect(&data_ov004_02292468);
    data_ov004_02292394 = 1;
    return 1;
}

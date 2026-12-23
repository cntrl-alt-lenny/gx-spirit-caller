#pragma thumb on
#include "ov004_warp.h"
/* The thread: runs the set-up, leaves the network and reports. */
void func_ov004_021e0da0(void *unused) {
    int result = func_ov004_021e0de0();
    data_ov004_022923a8 = result;
    func_ov004_021e20c0();
    if (result == 1) {
        data_ov004_02292368 = 6;
    } else {
        data_ov004_02292368 = 7;
    }
    data_ov004_0220a0e8 = -1;
    func_ov004_021def00();
}

#pragma thumb on
#include "ov004_warp.h"
/* The thread: runs the set-up, leaves the network and reports. */
void func_ov004_021e0fb4(void *unused) {
    int result = func_ov004_021e0ff4();
    data_ov004_02292608 = result;
    func_ov004_021e22d4();
    if (result == 1) {
        data_ov004_022925c8 = 6;
    } else {
        data_ov004_022925c8 = 7;
    }
    data_ov004_0220a348 = -1;
    func_ov004_021df114();
}

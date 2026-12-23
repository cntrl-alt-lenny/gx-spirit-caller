#pragma thumb on
#include "ov004_warp.h"
/* How the set-up is doing. */
int func_ov004_021df148(WarpStatus *out) {
    out->step = data_ov004_022925c8;
    if (data_ov004_0220a348 == -1) {
        out->timeLeft = -1;
    } else {
        out->timeLeft = data_ov004_0220a348 - func_ov004_021df42c();
    }
    out->result = data_ov004_02292608;
    return 1;
}

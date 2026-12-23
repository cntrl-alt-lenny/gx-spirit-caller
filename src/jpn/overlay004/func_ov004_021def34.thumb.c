#pragma thumb on
#include "ov004_warp.h"
/* How the set-up is doing. */
int func_ov004_021def34(WarpStatus *out) {
    out->step = data_ov004_02292368;
    if (data_ov004_0220a0e8 == -1) {
        out->timeLeft = -1;
    } else {
        out->timeLeft = data_ov004_0220a0e8 - func_ov004_021df218();
    }
    out->result = data_ov004_022923a8;
    return 1;
}

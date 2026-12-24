#pragma thumb on
#include "ov004_warp.h"

/* How the set-up is doing. */
int Ov004_GetWarpStatus(WarpStatus *out) {
    out->step = gOv004_WarpStep;
    if (gOv004_WarpDeadline == -1) {
        out->timeLeft = -1;
    } else {
        out->timeLeft = gOv004_WarpDeadline - Ov004_GetWarpTime();
    }
    out->result = gOv004_WarpResult;
    return 1;
}

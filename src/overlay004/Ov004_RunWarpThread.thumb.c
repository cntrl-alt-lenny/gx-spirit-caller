#pragma thumb on
#include "ov004_warp.h"

/* The thread: runs the set-up, leaves the network and reports. */
void Ov004_RunWarpThread(void *unused) {
    int result = Ov004_RunWarpSetup();

    gOv004_WarpResult = result;
    Ov004_LeaveWarpNetwork();
    if (result == WARP_OK) {
        gOv004_WarpStep = WARP_STEP_DONE;
    } else {
        gOv004_WarpStep = WARP_STEP_ENDED;
    }
    gOv004_WarpDeadline = -1;
    Ov004_ReportWarpStatus();
}

#pragma thumb on
#include "ov004_warp.h"

/* The thread: runs the set-up, leaves the network and reports. */
void Ov004_RunWarpThread(void *unused) {
    int result = Ov004_RunWarpSetup();

    gOv004_WarpResult = result;
    Ov004_LeaveWarpNetwork();
    if (result == 1) {
        gOv004_WarpStep = 6;
    } else {
        gOv004_WarpStep = 7;
    }
    gOv004_WarpDeadline = -1;
    Ov004_ReportWarpStatus();
}

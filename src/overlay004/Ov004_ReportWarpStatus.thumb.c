#pragma thumb on
#include "ov004_warp.h"

/* Reports how the set-up is doing. */
void Ov004_ReportWarpStatus(void) {
    WarpStatus status;

    Ov004_GetWarpStatus(&status);
    gOv004_WarpReportFunc(&status);
}

#pragma thumb on
#include "game/ov004_wifi_scene.h"
#include "ov004_warp.h"

/* Stops the set-up and waits for its thread, then shuts the driver down. */
int Ov004_StopWarpClient(void) {
    int step;
    int result;

    if (gOv004_WarpThreadStarted != 0) {
        step = gOv004_WarpStep;
        gOv004_WarpStopping = 1;
        while (gOv004_WarpStep >= WARP_STEP_STARTED && gOv004_WarpStep <= WARP_STEP_HAS_KEY) {
            OS_Sleep(100);
        }
        OS_Sleep(500);
        while (OS_IsThreadTerminated(&gOv004_WarpThread) == 0) {
            OS_WakeupThreadDirect(&gOv004_WarpThread);
            OS_JoinThread(&gOv004_WarpThread);
        }
        if (gOv004_WarpStack != 0) {
            gOv004_WarpFreeFunc(gOv004_WarpStack);
            gOv004_WarpStack = 0;
        }
        gOv004_WarpThreadStarted = 0;
        if (step != gOv004_WarpStep) {
            Ov004_ReportWarpStatus();
        }
    }
    if (gOv004_WarpDriverStarted > 0) {
        result = Ov004_EndWarpDriver();
        gOv004_WarpDriverStarted = 0;
        return result;
    }
    return WARP_WRONG_MOMENT;
}

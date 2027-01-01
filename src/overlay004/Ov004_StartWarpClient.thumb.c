#pragma thumb on
#include "ov004_warp.h"

/* Starts the driver, then the set-up in a thread of its own. */
int Ov004_StartWarpClient(int priority, int count, void (*report)(WarpStatus *status),
                          void *(*alloc)(int size), void (*release)(void *p), int stackSize) {
    int result;

    if (gOv004_WarpStep >= WARP_STEP_STARTED && gOv004_WarpStep <= WARP_STEP_HAS_KEY) {
        return WARP_WRONG_MOMENT;
    }
    gOv004_WarpScanSize = count;
    gOv004_WarpStep = WARP_STEP_ENDED;
    gOv004_WarpReportFunc = report;
    gOv004_WarpMallocFunc = alloc;
    gOv004_WarpFreeFunc = release;
    gOv004_WarpStackSize = stackSize;
    result = Ov004_StartWarpDriver(count);
    gOv004_WarpDriverStarted = 1;
    if (result < 0) {
        gOv004_WarpResult = result;
        return result;
    }
    gOv004_WarpStack = gOv004_WarpMallocFunc(gOv004_WarpStackSize);
    if (gOv004_WarpStack == 0) {
        gOv004_WarpResult = WARP_NO_MEMORY;
        return gOv004_WarpResult;
    }
    if (OS_IsThreadAvailable() != 1) {
        gOv004_WarpResult = WARP_NO_THREAD;
        return gOv004_WarpResult;
    }
    OS_CreateThread(&gOv004_WarpThread, Ov004_RunWarpThread, 0,
                    gOv004_WarpStack + (gOv004_WarpStackSize & ~7), gOv004_WarpStackSize, priority);
    gOv004_WarpStep = WARP_STEP_STARTED;
    gOv004_WarpDeadline = Ov004_GetWarpTime() + 60000;
    gOv004_WarpStopping = 0;
    __builtin__clear(&gOv004_WarpSettings, sizeof(gOv004_WarpSettings));
    Ov004_ReportWarpStatus();
    OS_WakeupThreadDirect(&gOv004_WarpThread);
    gOv004_WarpThreadStarted = 1;
    return 1;
}

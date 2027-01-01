#pragma thumb on
#include "ov004_warp.h"

/* Shuts the driver down and gives its memory back. */
int Ov004_EndWarpDriver(void) {
    int running = 1;
    int message;

    if (Ov004_EndWarpWcm() != 0) {
        do {
            OS_Sleep(10);
            while ((message = Ov004_TakeWarpMessage()) != 0) {
                switch (message) {
                case DRIVER_MESSAGE_SCAN_ROUND:
                case DRIVER_MESSAGE_FOUND:
                    break;
                case DRIVER_MESSAGE_CLOSED:
                    running = 0;
                    break;
                default:
                    running = 0;
                    break;
                }
            }
        } while (running);
    }
    if (gOv004_WarpDriverMemory != 0) {
        gOv004_WarpFreeFunc(gOv004_WarpDriverMemory);
        gOv004_WarpDriverMemory = 0;
    }
    return 1;
}

#pragma thumb on
#include "ov004_warp.h"

/* Leaves the network. */
void Ov004_LeaveWarpNetwork(void) {
    int running = 1;
    int message;

    if (gOv004_WarpHasJoined != 0) {
        if (Ov004_LeaveWarpWcm() != 0) {
            do {
                OS_Sleep(10);
                while ((message = Ov004_TakeWarpMessage()) != 0) {
                    switch (message) {
                    case DRIVER_MESSAGE_SCAN_ROUND:
                    case DRIVER_MESSAGE_FOUND:
                        break;
                    case DRIVER_MESSAGE_LEFT:
                        running = 0;
                        break;
                    default:
                        running = 0;
                        break;
                    }
                }
            } while (running);
        }
        gOv004_WarpHasJoined = 0;
    }
    if (gOv004_WarpSocketsRunning != 0) {
        gOv004_WarpSocketsRunning = 0;
        SOC_CleanUpSockets();
    }
}

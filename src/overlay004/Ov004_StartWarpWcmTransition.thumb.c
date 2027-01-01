#pragma thumb on
#include "ov004_warp.h"

/* Starts what leads to the idle state: the start-up, the end of the scan or leaving the network.
 * Returns 1 when that is under way, 0 in every other state. */
int Ov004_StartWarpWcmTransition(void) {
    switch (gOv004_WarpDriverState) {
    case DRIVER_SCANNING:
        if (WCM_SearchAsync(0, 0, 0) != WCM_RESULT_STARTED) {
            return 0;
        }
        break;
    case DRIVER_JOINED:
        if (WCM_DisconnectAsync() != WCM_RESULT_STARTED) {
            return 0;
        }
        break;
    case DRIVER_READY:
        if (WCM_StartupAsync(gOv004_WarpWcmConfig, Ov004_HandleWarpWcmAnswer) !=
            WCM_RESULT_STARTED) {
            return 0;
        }
        break;
    /* These fail like any other; they are listed for the jump table. */
    case DRIVER_OFF:
    case DRIVER_ENDING:
    case DRIVER_IDLE:
    case DRIVER_BECOMING_IDLE:
    case DRIVER_STARTING_SCAN:
    case DRIVER_JOINING:
    default:
        return 0;
    }
    return 1;
}

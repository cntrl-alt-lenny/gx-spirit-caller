#pragma thumb on
#include "ov004_aoss.h"

/* Finishes the step the driver is in: starts it, ends the scan or leaves the
 * network. Returns 1 when that is under way. */
int Ov004_FinishAossWcmStep(void) {
    switch (gOv004_AossDriverState) {
    case 5:
        if (WCM_SearchAsync(0, 0, 0) != 3) {
            return 0;
        }
        break;
    case 7:
        if (WCM_DisconnectAsync() != 3) {
            return 0;
        }
        break;
    case 1:
        if (WCM_StartupAsync(gOv004_AossWcmConfig, Ov004_HandleAossWcmAnswer) != 3) {
            return 0;
        }
        break;
    /* These fail like any other; they are listed for the jump table. */
    case 0:
    case 2:
    case 3:
    case 4:
    case 6:
    case 8:
    default:
        return 0;
    }
    return 1;
}

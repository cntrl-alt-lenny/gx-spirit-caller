#pragma thumb on
#include "ov004_aoss.h"
/* Finishes the step the driver is in: starts it, ends the scan or leaves the
 * network. Returns 1 when that is under way. */
int func_ov004_021dead0(void) {
    switch (data_ov004_022922f8) {
    case 5:
        if (WCM_SearchAsync(0, 0, 0) != 3) return 0;
        break;
    case 7:
        if (WCM_DisconnectAsync() != 3) return 0;
        break;
    case 1:
        if (WCM_StartupAsync(data_ov004_022922e8, func_ov004_021deb54) != 3) return 0;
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

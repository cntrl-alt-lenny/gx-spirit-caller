#pragma thumb on
#include "ov004_aoss.h"

extern int SOC_CleanUpSockets(void);

/* Closes the socket library, then the wireless connection. */
int Ov004_StopAossSockets(void) {
    if (SOC_CleanUpSockets() < 0) {
        return -1;
    }
    return -(Ov004_LeaveAossNetwork() != 0);
}

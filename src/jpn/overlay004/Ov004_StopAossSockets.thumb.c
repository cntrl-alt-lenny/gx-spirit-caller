#pragma thumb on
#include "../game/gs_sockets.h"
#include "ov004_aoss.h"

/* Closes the socket library, then the wireless connection. */
int Ov004_StopAossSockets(void) {
    if (SOC_CleanUpSockets() < 0) {
        return -1;
    }
    return -(Ov004_LeaveAossNetwork() != 0);
}

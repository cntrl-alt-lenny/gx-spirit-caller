#pragma thumb on
#include "ov004_aoss.h"

extern int func_0206e7b0(void);

/* Closes the socket library, then the wireless connection. */
int Ov004_StopAossSockets(void) {
    if (func_0206e7b0() < 0) {
        return -1;
    }
    return -(Ov004_LeaveAossNetwork() != 0);
}

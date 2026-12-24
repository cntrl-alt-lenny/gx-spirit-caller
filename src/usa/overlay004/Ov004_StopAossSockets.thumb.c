#pragma thumb on
#include "ov004_aoss.h"

extern int func_0206e73c(void);

/* Closes the socket library, then the wireless connection. */
int Ov004_StopAossSockets(void) {
    if (func_0206e73c() < 0) {
        return -1;
    }
    return -(Ov004_LeaveAossNetwork() != 0);
}

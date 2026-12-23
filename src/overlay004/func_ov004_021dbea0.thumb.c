#pragma thumb on
#include "ov004_aoss.h"
/* Closes the socket library, then the wireless connection. */
extern int func_0206e7b0(void);
int func_ov004_021dbea0(void) {
    if (func_0206e7b0() < 0) return -1;
    return -(func_ov004_021de5fc() != 0);
}

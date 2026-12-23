#pragma thumb on
#include "ov004_aoss.h"
/* Closes the socket library, then the wireless connection. */
extern int func_0206e73c(void);
int func_ov004_021dbc8c(void) {
    if (func_0206e73c() < 0) return -1;
    return -(func_ov004_021de3e8() != 0);
}

#pragma thumb on
#include "ov004_warp.h"
/* free, for the sockets. */
void func_ov004_021e2460(int name, void *p, int size) {
    if (p != 0 && size > 0) {
        OS_LockMutex(&data_ov004_022923ec);
        data_ov004_0229233c(p);
        OS_UnlockMutex(&data_ov004_022923ec);
    }
}

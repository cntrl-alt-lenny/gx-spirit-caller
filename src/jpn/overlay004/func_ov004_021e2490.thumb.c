#pragma thumb on
#include "ov004_warp.h"
/* malloc, for the sockets. */
void *func_ov004_021e2490(int name, int size) {
    void *p;
    if (size > 0) {
        OS_LockMutex(&data_ov004_022923ec);
        p = data_ov004_02292334(size);
        OS_UnlockMutex(&data_ov004_022923ec);
        return p;
    }
    return 0;
}

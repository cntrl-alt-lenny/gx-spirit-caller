#pragma thumb on
#include "ov004_warp.h"
/* malloc, for the sockets. */
void *func_ov004_021e26a4(int name, int size) {
    void *p;
    if (size > 0) {
        OS_LockMutex(&data_ov004_0229264c);
        p = data_ov004_02292594(size);
        OS_UnlockMutex(&data_ov004_0229264c);
        return p;
    }
    return 0;
}

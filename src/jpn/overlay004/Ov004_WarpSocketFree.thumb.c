#pragma thumb on
#include "ov004_warp.h"

/* free, for the sockets. */
void Ov004_WarpSocketFree(int name, void *p, int size) {
    if (p != 0 && size > 0) {
        OS_LockMutex(&gOv004_WarpSocketMutex);
        gOv004_WarpFreeFunc(p);
        OS_UnlockMutex(&gOv004_WarpSocketMutex);
    }
}

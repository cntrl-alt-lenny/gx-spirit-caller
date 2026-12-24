#pragma thumb on
#include "ov004_warp.h"

/* malloc, for the sockets. */
void *Ov004_WarpSocketAlloc(int name, int size) {
    void *p;

    if (size > 0) {
        OS_LockMutex(&gOv004_WarpSocketMutex);
        p = gOv004_WarpMallocFunc(size);
        OS_UnlockMutex(&gOv004_WarpSocketMutex);
        return p;
    }
    return 0;
}

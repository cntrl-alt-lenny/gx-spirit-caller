#include <nitro/os_sync.h>

extern int gCpsComputePriority;
extern char gOsThreadInfo[];

int enter_computebound(void) {
    if ((unsigned int)gCpsComputePriority >= 0x20) {
        return -1;
    }
    void *p = *(void **)(gOsThreadInfo + 4);
    int result = OS_GetThreadPriority(p);
    OS_SetThreadPriority(p, gCpsComputePriority);
    return result;
}

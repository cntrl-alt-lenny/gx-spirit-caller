#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

extern int gCpsComputePriority;
extern OSThreadInfo gOsThreadInfo;

int enter_computebound(void) {
    if ((unsigned int)gCpsComputePriority >= 0x20) {
        return -1;
    }
    OSThread *thread = gOsThreadInfo.current;
    int oldPriority = OS_GetThreadPriority(thread);
    OS_SetThreadPriority(thread, gCpsComputePriority);
    return oldPriority;
}

#include <nitro/os_sync.h>

extern void *gOsThreadInfo[];

void exit_computebound(int id) {
    if ((unsigned int)id >= 0x20) {
        return;
    }
    OS_SetThreadPriority(gOsThreadInfo[1], id);
}

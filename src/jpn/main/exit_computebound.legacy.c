#include "../game/thread_state.h"
#include <nitro/os_sync.h>

void exit_computebound(int id) {
    if ((unsigned int)id >= 0x20) {
        return;
    }
    OS_SetThreadPriority(gOsThreadInfo.current, id);
}

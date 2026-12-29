#include "../game/os_state.h"
#include "../game/thread_ops.h"

int OS_IsThreadAvailable(void) {
    return gOsThreadAvailable;
}

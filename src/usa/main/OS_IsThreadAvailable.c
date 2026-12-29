#include "../game/thread_ops.h"

extern int gOsThreadAvailable;

int OS_IsThreadAvailable(void) {
    return gOsThreadAvailable;
}

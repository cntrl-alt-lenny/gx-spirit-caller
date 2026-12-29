#include "../game/os_state.h"
#include "../game/thread_ops.h"

unsigned int OSi_GetUnusedThreadId(void) {
    return ++gOsLastThreadId;
}

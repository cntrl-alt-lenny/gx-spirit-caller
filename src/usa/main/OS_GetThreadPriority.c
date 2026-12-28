#include <nitro/os_thread.h>

/* The lowest number runs first. */
int OS_GetThreadPriority(OSThread *thread) {
    return thread->priority;
}

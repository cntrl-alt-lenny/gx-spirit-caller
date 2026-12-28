#include <nitro/os_thread.h>

int OS_IsThreadTerminated(OSThread *thread) {
    return thread->state == OS_THREAD_ENDED;
}

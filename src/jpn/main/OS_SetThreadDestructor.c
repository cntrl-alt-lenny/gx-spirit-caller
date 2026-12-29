#include "../game/thread_ops.h"
#include <nitro/os_thread.h>

/* OSi_ExitThread calls destructor with the exit value; NULL for none. */
void OS_SetThreadDestructor(OSThread *thread, void (*destructor)(int value)) {
    thread->destructor = destructor;
}

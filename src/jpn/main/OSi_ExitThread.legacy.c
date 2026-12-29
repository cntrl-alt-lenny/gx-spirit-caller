#include "../game/thread_state.h"
#include "../game/thread_ops.h"
#include <nitro/os_irq.h>

#include <nitro/os_thread.h>

void OSi_ExitThread(int value) {
    OSThread *thread = *gOsCurrentThreadPtr;
    void (*destructor)(int) = thread->destructor;
    if (destructor != 0) {
        thread->destructor = 0;
        destructor(value);
        OS_DisableIrq();
    }
    OSi_ExitThread_Destroy();
}

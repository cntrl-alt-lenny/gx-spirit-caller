#include "../game/thread_ops.h"
#include <nitro/os_irq.h>

#include <nitro/os_thread.h>

extern OSThread **gOsCurrentThreadPtr;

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

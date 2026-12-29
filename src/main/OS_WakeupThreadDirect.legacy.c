#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

extern void OSi_RescheduleThread(void);

void OS_WakeupThreadDirect(void *thread) {
    OSThread *target = thread;
    int saved = OS_DisableIrq();
    target->state = OS_THREAD_READY;
    OSi_RescheduleThread();
    OS_RestoreIrq(saved);
}

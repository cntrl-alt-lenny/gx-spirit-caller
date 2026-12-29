#include "../game/thread_ops.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

void OS_RescheduleThread(void) {
    int saved = OS_DisableIrq();
    OSi_RescheduleThread();
    OS_RestoreIrq(saved);
}

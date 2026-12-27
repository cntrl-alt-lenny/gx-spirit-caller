#include "../game/memory.h"

#include <nitro/os_irq.h>

void Task_InvokeLockedIrq(void *block) {
    int irq = OS_DisableIrq();

    if (block != 0) {
        Task_InvokeLocked(block);
    }

    OS_RestoreIrq(irq);
}

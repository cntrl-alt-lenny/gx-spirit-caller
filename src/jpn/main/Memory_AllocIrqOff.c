#include "../game/memory.h"

#include <nitro/os_irq.h>

void *Memory_AllocIrqOff(int size) {
    int irq = OS_DisableIrq();
    void *result = Task_PostLocked(size, -4, 3);

    OS_RestoreIrq(irq);
    return result;
}

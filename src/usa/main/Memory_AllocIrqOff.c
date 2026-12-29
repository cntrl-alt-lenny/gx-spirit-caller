#include "../game/memory.h"

#include <nitro/os_irq.h>

void *Memory_AllocIrqOff(int size) {
    int irq = OS_DisableIrq();
    void *result = Memory_AllocForGroup(size, -4, 3);

    OS_RestoreIrq(irq);
    return result;
}

#include "../game/memory.h"

#include <nitro/os_irq.h>

void Memory_FreeBlockIrqOff(void *block) {
    int irq = OS_DisableIrq();

    if (block != 0) {
        Memory_FreeBlock(block);
    }

    OS_RestoreIrq(irq);
}

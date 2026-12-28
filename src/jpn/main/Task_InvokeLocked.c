#include "../game/memory.h"

/* Frees a block of the main heap with interrupts off and counts it off gMemoryState.blocks. 0 is allowed.
 * (The name is older than this reading.) */

#include <nitro/os_irq.h>
#include <nnsys/fnd_heap.h>

void Task_InvokeLocked(void *block) {
    int irq;

    if (block == 0) {
        return;
    }

    gMemoryState.blocks--;
    irq = OS_DisableIrq();
    NNS_FndFreeToExpHeap(gMemoryState.heap, block);
    OS_RestoreIrq(irq);
}

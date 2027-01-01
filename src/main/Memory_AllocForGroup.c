#include "game/heap_ops.h"
#include "game/memory.h"

#include <nitro/os_irq.h>
#include <nnsys/fnd_heap.h>

extern void Memory_DoNothing(void);        /* called on allocation failure */

/* Allocates `size` bytes of the main heap for a group, with interrupts off, and counts the block
 * in gMemoryState.blocks. Returns 0 when the heap is full; the count goes up all the same. */
void *Memory_AllocForGroup(int size, int alignment, int group) {
    int irq = OS_DisableIrq();
    void *block;

    Heap_SetAllocationGroup(gMemoryState.heap, (u16)group);
    block = NNS_FndAllocFromExpHeapEx(gMemoryState.heap, size, alignment);
    OS_RestoreIrq(irq);
    gMemoryState.blocks++;
    if (block == 0) {
        Memory_DoNothing();
    }
    return block;
}

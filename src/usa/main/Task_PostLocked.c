#include "../game/memory.h"

/* Allocates `size` bytes of the main heap for a group, with interrupts off, and counts the block in
 * gMemoryState.blocks. (The name is older than this reading.) */

#include <nitro/os_irq.h>
#include <nnsys/fnd_heap.h>

/* Set the group for following allocations. */
struct FndHeapHead;
extern u16 Heap_SetAllocationGroup(struct FndHeapHead *heap, u16 group);
extern void func_020067dc(void);        /* called on allocation failure */

void *Task_PostLocked(int size, int alignment, int group) {
    int irq = OS_DisableIrq();
    void *block;

    Heap_SetAllocationGroup(gMemoryState.heap, (u16)group);
    block = NNS_FndAllocFromExpHeapEx(gMemoryState.heap, size, alignment);
    OS_RestoreIrq(irq);

    gMemoryState.blocks++;
    if (block == 0) {
        func_020067dc();
    }
    return block;
}

#include "../game/memory.h"

/* Task_PostLocked: Task_InvokeLocked sibling — see scouting doc #175.
 * Body: IRQ-bracketed 2-worker dispatch + blocks increment +
 * failure cleanup.
 *
 * 21 insns + 1 pool word, 0x74 bytes. Register reuse is critical:
 * r4 holds group initially, then irq-mask; r5 holds alignment then
 * block. Passing group as `int` (not `unsigned short`) lets mwcc
 * emit the `lsl 16; lsr 16` zero-extension that baserom uses and
 * free r4 for reuse.
 */

#include <nitro/os_irq.h>
#include <nnsys/fnd_heap.h>

/* Set the group for following allocations. */
extern u16 func_0207d284(void *heap, u16 group);
extern void func_020067dc(void);        /* called on allocation failure */

void *Task_PostLocked(int size, int alignment, int group) {
    int irq = OS_DisableIrq();
    void *block;

    func_0207d284(data_02104e3c.heap, (u16)group);
    block = NNS_FndAllocFromExpHeapEx(data_02104e3c.heap, size, alignment);
    OS_RestoreIrq(irq);

    data_02104e3c.blocks++;
    if (block == 0) {
        func_020067dc();
    }
    return block;
}

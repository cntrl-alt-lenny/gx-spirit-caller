#include "game/memory.h"

/* Task_PostLocked: Task_InvokeLocked sibling — see scouting doc #175.
 * Body: IRQ-bracketed 2-worker dispatch + blocks increment +
 * failure cleanup.
 *
 *     stmdb sp!, {r4, r5, r6, lr}
 *     mov   r6, r0                    ; cache size
 *     mov   r5, r1                    ; cache alignment
 *     mov   r4, r2                    ; cache group
 *     bl    OS_DisableIrq
 *     mov   r1, r4, lsl #0x10         ; zero-extend group to u16
 *     ldr   r2, .L_0200686c
 *     mov   r4, r0                    ; reuse r4 for irq mask
 *     ldr   r0, [r2, #0x1c]
 *     mov   r1, r1, lsr #0x10
 *     bl    func_0207d36c
 *     ldr   r0, .L_0200686c
 *     mov   r1, r6
 *     ldr   r0, [r0, #0x1c]
 *     mov   r2, r5
 *     bl    NNS_FndAllocFromExpHeapEx
 *     mov   r5, r0                    ; reuse r5 for block
 *     mov   r0, r4
 *     bl    OS_RestoreIrq
 *     ldr   r0, .L_0200686c
 *     cmp   r5, #0x0
 *     ldr   r1, [r0, #0x18]
 *     add   r1, r1, #0x1
 *     str   r1, [r0, #0x18]
 *     bne   .L_02006864
 *     bl    func_020067f8
 *   .L_02006864:
 *     mov   r0, r5
 *     ldmia sp!, {r4, r5, r6, pc}
 *   .L_0200686c: .word data_02104f1c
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
extern u16 func_0207d36c(void *heap, u16 group);
extern void func_020067f8(void);        /* called on allocation failure */

void *Task_PostLocked(int size, int alignment, int group) {
    int irq = OS_DisableIrq();
    void *block;

    func_0207d36c(data_02104f1c.heap, (u16)group);
    block = NNS_FndAllocFromExpHeapEx(data_02104f1c.heap, size, alignment);
    OS_RestoreIrq(irq);

    data_02104f1c.blocks++;
    if (block == 0) {
        func_020067f8();
    }
    return block;
}

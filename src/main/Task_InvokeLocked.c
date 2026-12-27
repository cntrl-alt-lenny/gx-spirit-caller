#include "game/memory.h"

/* Task_InvokeLocked: second non-trivial hard-tier narrative beat —
 * NULL-checked entry point that takes a lock (disables IRQs),
 * dispatches to a worker through a global state slot, and releases
 * the lock on return.
 *
 * Disassembly (build/eur/asm/_dsd_gap@main_*.s):
 *
 *     stmdb sp!, {r3, r4, r5, lr}
 *     movs  r5, r0                        ; r5 = block; set flags
 *     ldmeqia sp!, {r3, r4, r5, pc}       ; block == NULL -> return
 *     ldr   r0, .L_020068b0                ; r0 = &data_02104f1c
 *     ldr   r1, [r0, #0x18]
 *     sub   r1, r1, #0x1
 *     str   r1, [r0, #0x18]                ; data_02104f1c._0x18--
 *     bl    OS_DisableIrq                  ; irq = disable_irqs()
 *     ldr   r1, .L_020068b0                ; reload data_02104f1c
 *     mov   r4, r0                         ; cache irq IRQ mask
 *     ldr   r0, [r1, #0x1c]                ; size = data_02104f1c._0x1c
 *     mov   r1, r5                         ; alignment = block
 *     bl    NNS_FndFreeToExpHeap                  ; worker(_0x1c, block)
 *     mov   r0, r4
 *     bl    OS_RestoreIrq                  ; restore_irqs(irq)
 *     ldmia sp!, {r3, r4, r5, pc}
 *   .L_020068b0: .word data_02104f1c
 *
 * 16 ARM instructions + 1 pool word, 0x44 bytes.
 *
 * Control flow:
 *   - Early return if block is null (`movs` sets flags in place of a
 *     separate `cmp` + `b`; the `ldmeqia` merges the conditional
 *     return).
 *   - Decrements a blocks field at offset 0x18.
 *   - OS_DisableIrq is the NDS "disable IRQs, return previous mask"
 *     primitive (writes CPSR.I bit 7). Paired with OS_RestoreIrq
 *     which restores the irq mask — classic enter/exit critical
 *     section pair.
 *   - Between the IRQ bracket, dispatches to NNS_FndFreeToExpHeap with the
 *     stored "handler" pointer from state offset 0x1c and the
 *     caller's block.
 *
 * The `ldr r1, .L_...` reload after the `bl OS_DisableIrq` is mwcc's
 * standard reload pattern — OS_DisableIrq may clobber r0..r3, so the
 * data pointer needs to be rematerialized. r5 (block) is callee-irq,
 * so that survives.
 */

#include <nitro/os_irq.h>
#include <nnsys/fnd_heap.h>

void Task_InvokeLocked(void *block) {
    int irq;

    if (block == 0) {
        return;
    }

    data_02104f1c.blocks--;
    irq = OS_DisableIrq();
    NNS_FndFreeToExpHeap(data_02104f1c.heap, block);
    OS_RestoreIrq(irq);
}

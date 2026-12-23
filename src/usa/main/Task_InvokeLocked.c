/* Task_InvokeLocked: second non-trivial hard-tier narrative beat —
 * NULL-checked entry point that takes a lock (disables IRQs),
 * dispatches to a worker through a global state slot, and releases
 * the lock on return.
 *
 * 16 ARM instructions + 1 pool word, 0x44 bytes.
 *
 * Control flow:
 *   - Early return if p is null (`movs` sets flags in place of a
 *     separate `cmp` + `b`; the `ldmeqia` merges the conditional
 *     return).
 *   - Decrements a counter field at offset 0x18.
 *   - OS_DisableIrq is the NDS "disable IRQs, return previous mask"
 *     primitive (writes CPSR.I bit 7). Paired with OS_RestoreIrq
 *     which restores the saved mask — classic enter/exit critical
 *     section pair.
 *   - Between the IRQ bracket, dispatches to NNS_FndFreeToExpHeap with the
 *     stored "handler" pointer from state offset 0x1c and the
 *     caller's p.
 *
 * The `ldr r1, .L_...` reload after the `bl OS_DisableIrq` is mwcc's
 * standard reload pattern — OS_DisableIrq may clobber r0..r3, so the
 * data pointer needs to be rematerialized. r5 (p) is callee-saved,
 * so that survives.
 */

#include <nitro/os_irq.h>
#include <nnsys/fnd_heap.h>

typedef struct {
    char     _pad_00[0x18];
    int      counter;         /* +0x18 — decremented per call */
    void    *handler_ctx;     /* +0x1c — passed to worker */
} manager_t;

extern manager_t data_02104e3c;

void Task_InvokeLocked(void *p) {
    int saved;

    if (p == 0) return;

    data_02104e3c.counter--;
    saved = OS_DisableIrq();
    NNS_FndFreeToExpHeap(data_02104e3c.handler_ctx, p);
    OS_RestoreIrq(saved);
}

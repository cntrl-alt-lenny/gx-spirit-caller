/* OS_RescheduleThread: IRQ-bracketed call wrapper. Saves disable-mask
 * to r4, calls OSi_RescheduleThread, restores. Style A epilogue
 * (`pop {r4, lr}; bx lr`) → .legacy.c.
 *
 *     stmdb sp!, {r4, lr}
 *     bl    OS_DisableIrq
 *     mov   r4, r0
 *     bl    OSi_RescheduleThread
 *     mov   r0, r4
 *     bl    OS_RestoreIrq
 *     ldmia sp!, {r4, lr}
 *     bx    lr
 */

#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

void OS_RescheduleThread(void) {
    int saved = OS_DisableIrq();
    OSi_RescheduleThread();
    OS_RestoreIrq(saved);
}

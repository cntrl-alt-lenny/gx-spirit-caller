/* Task_ClearMemory: irq-disable + helper + irq-restore.
 *
 *     push {r4, r5, r6, lr}
 *     mov r6, r0; mov r5, r1
 *     bl OS_DisableIrq; mov r4, r0
 *     mov r0, r6; mov r2, r5; mov r1, #0
 *     bl MI_CpuFill8(self, 0, n)
 *     mov r0, r4; bl OS_RestoreIrq; pop
 */
#include <nitro/mi.h>
#include <nitro/os_irq.h>

void Task_ClearMemory(void *self, int n) {
    int saved = OS_DisableIrq();
    MI_CpuFill8(self, 0, n);
    OS_RestoreIrq(saved);
}

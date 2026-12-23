/* PxiFifoCallback: critsec — disable, helper(arg1), restore (sp2p3 .legacy.c).
 *
 *     push  {r4, r5, lr}
 *     sub   sp, sp, #0x4
 *     mov   r5, r1
 *     bl    OS_DisableIrq
 *     mov   r4, r0
 *     mov   r0, r5
 *     bl    SNDi_CallAlarmHandler
 *     mov   r0, r4
 *     bl    OS_RestoreIrq
 *     add   sp, sp, #0x4
 *     pop   {r4, r5, lr}
 *     bx    lr
 */

#include <nitro/os_irq.h>

extern void SNDi_CallAlarmHandler(void *arg);

void PxiFifoCallback(int dummy, void *arg1) {
    int saved = OS_DisableIrq();
    SNDi_CallAlarmHandler(arg1);
    OS_RestoreIrq(saved);
}

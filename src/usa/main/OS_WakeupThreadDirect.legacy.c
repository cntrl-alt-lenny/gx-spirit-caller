/* OS_WakeupThreadDirect: critsec — disable, set flag, helper, restore (sp2p3 .legacy.c).
 *
 *     push  {r4, r5, lr}
 *     sub   sp, sp, #0x4
 *     mov   r5, r0
 *     bl    OS_DisableIrq
 *     mov   r1, #0x1
 *     mov   r4, r0
 *     str   r1, [r5, #0x64]
 *     bl    OSi_RescheduleThread
 *     mov   r0, r4
 *     bl    OS_RestoreIrq
 *     add   sp, sp, #0x4
 *     pop   {r4, r5, lr}
 *     bx    lr
 */

#include <nitro/os_irq.h>

typedef struct {
    char            _pad[0x64];
    unsigned int    flag;        /* +0x64 */
} ctx_020919d8_t;

extern void OSi_RescheduleThread(void);

void OS_WakeupThreadDirect(ctx_020919d8_t *ctx) {
    int saved = OS_DisableIrq();
    ctx->flag = 1;
    OSi_RescheduleThread();
    OS_RestoreIrq(saved);
}

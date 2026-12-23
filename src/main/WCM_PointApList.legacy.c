/* WCM_PointApList: critsec — multi-bail with offset-return (sp2p3 .legacy.c).
 *
 *     push  {r4, r5, lr}
 *     sub   sp, sp, #0x4
 *     mov   r4, r0
 *     bl    OS_DisableIrq
 *     mov   r5, r0
 *     bl    WCMi_GetSystemWork
 *     cmp   r0, #0x0
 *     bne   .L_0207c790
 *     mov   r0, r5
 *     bl    OS_RestoreIrq
 *     add   sp, sp, #0x4
 *     mov   r0, #0x0
 *     pop   {r4, r5, lr}
 *     bx    lr
 * .L_0207c790:
 *     mov   r0, r4
 *     bl    WcmSearchIndexedApList
 *     movs  r4, r0
 *     bne   .L_0207c7b8
 *     mov   r0, r5
 *     bl    OS_RestoreIrq
 *     add   sp, sp, #0x4
 *     mov   r0, #0x0
 *     pop   {r4, r5, lr}
 *     bx    lr
 * .L_0207c7b8:
 *     mov   r0, r5
 *     bl    OS_RestoreIrq
 *     add   r0, r4, #0x10
 *     add   sp, sp, #0x4
 *     pop   {r4, r5, lr}
 *     bx    lr
 */

#include <nitro/os_irq.h>
#include <nitro/wcm.h>

extern void *WcmSearchIndexedApList(void *arg);

void *WCM_PointApList(void *arg) {
    int saved = OS_DisableIrq();
    if (WCMi_GetSystemWork() == 0) {
        OS_RestoreIrq(saved);
        return 0;
    }
    {
        void *r = WcmSearchIndexedApList(arg);
        if (r == 0) {
            OS_RestoreIrq(saved);
            return 0;
        }
        OS_RestoreIrq(saved);
        return (char *)r + 0x10;
    }
}

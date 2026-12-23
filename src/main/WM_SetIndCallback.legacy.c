/* WM_SetIndCallback: critsec — disable, query, branch-store-or-return, restore (sp2p3 .legacy.c).
 *
 *     push  {r4, r5, r6, lr}
 *     mov   r6, r0
 *     bl    OS_DisableIrq
 *     mov   r5, r0
 *     bl    WMi_CheckInitialized
 *     movs  r4, r0
 *     beq   .L_0209e900
 *     mov   r0, r5
 *     bl    OS_RestoreIrq
 *     mov   r0, r4
 *     pop   {r4, r5, r6, lr}
 *     bx    lr
 * .L_0209e900:
 *     bl    WMi_GetSystemWork
 *     str   r6, [r0, #0xc8]
 *     mov   r0, r5
 *     bl    OS_RestoreIrq
 *     mov   r0, #0x0
 *     pop   {r4, r5, r6, lr}
 *     bx    lr
 */

#include <nitro/os_irq.h>

typedef struct {
    char    _pad[0xc8];
    void   *field_c8;            /* +0xc8 */
} obj_0209e8d0_t;

extern int WMi_CheckInitialized(void);
extern obj_0209e8d0_t *WMi_GetSystemWork(void);

int WM_SetIndCallback(void *arg) {
    int saved = OS_DisableIrq();
    int r = WMi_CheckInitialized();
    if (r != 0) {
        OS_RestoreIrq(saved);
        return r;
    }
    WMi_GetSystemWork()->field_c8 = arg;
    OS_RestoreIrq(saved);
    return 0;
}

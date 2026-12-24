/* OS_SetSwitchThreadCallback: IRQ-bracketed swap of `gOsThreadInfo[0xc]` with arg,
 * return previous value.
 *
 *     stmdb sp!, {r4, r5, lr}
 *     sub   sp, sp, #0x4
 *     mov   r5, r0
 *     bl    OS_DisableIrq
 *     ldr   r1, .L_02091744
 *     ldr   r4, [r1, #0xc]
 *     str   r5, [r1, #0xc]
 *     bl    OS_RestoreIrq
 *     mov   r0, r4
 *     add   sp, sp, #0x4
 *     ldmia sp!, {r4, r5, lr}
 *     bx    lr
 *  .L_02091744: .word gOsThreadInfo
 *
 * Two callee-save (r4 = old, r5 = arg) + sub sp #4 alignment slot.
 */

#include <nitro/os_irq.h>

typedef struct {
    char _pad[0xc];
    int  f_c;
} state_021a63d0_t;

extern state_021a63d0_t gOsThreadInfo;

int OS_SetSwitchThreadCallback(int arg) {
    int saved = OS_DisableIrq();
    int old = gOsThreadInfo.f_c;
    gOsThreadInfo.f_c = arg;
    OS_RestoreIrq(saved);
    return old;
}

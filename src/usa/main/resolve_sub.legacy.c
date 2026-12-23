/* resolve_sub: P-9 early-return — zero-check, then sequenced helpers (sp2p3).
 *
 *     push  {r4, r5, r6, lr}
 *     sub   sp, sp, #0x8
 *     movs  r5, r1
 *     mov   r6, r0
 *     mov   r4, r2
 *     addeq sp, sp, #0x8
 *     mvneq r0, #0x0
 *     popeq {r4, r5, r6, lr}
 *     bxeq  lr
 *     bl    CPS_SocUse
 *     bl    CPS_SocDatagramMode
 *     mov   r2, r5
 *     mov   r0, #0x0
 *     mov   r1, #0x35
 *     bl    func_02070e90
 *     mov   r0, r6
 *     mov   r2, r4
 *     mov   r3, #0x0
 *     str   r3, [sp, #0x0]
 *     mov   r1, #0x1
 *     bl    resolve_common
 *     mov   r4, r0
 *     bl    CPS_SocRelease
 *     mov   r0, r4
 *     add   sp, sp, #0x8
 *     pop   {r4, r5, r6, lr}
 *     bx    lr
 */

#include <nitro/cps_soc.h>

extern void func_02070e90(int a, int b, int c);
extern int  resolve_common(int a, int b, int c, int d, int e);

int resolve_sub(int arg0, int arg1, int arg2) {
    int r;
    if (arg1 == 0) return -1;
    CPS_SocUse();
    CPS_SocDatagramMode();
    func_02070e90(0, 0x35, arg1);
    r = resolve_common(arg0, 1, arg2, 0, 0);
    CPS_SocRelease();
    return r;
}

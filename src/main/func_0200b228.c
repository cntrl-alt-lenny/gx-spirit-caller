/* func_0200b228: arg-shuffle + multiply by 0x68 + tail-call.
 * Same shape as func_0200b194 (already matched), different multiplier.
 *
 *     push  {r3, lr}
 *     mov   r3, #0x68
 *     mul   r3, r2, r3
 *     mov   r2, r0
 *     mov   r0, r1
 *     mov   r1, r2
 *     mov   r2, r3
 *     bl    MIi_CpuCopyFast
 *     mov   r0, #0x1
 *     pop   {r3, pc}
 */

#include <nitro/mi.h>

int func_0200b228(int a, int b, int c) {
    MIi_CpuCopyFast(b, a, c * 0x68);
    return 1;
}

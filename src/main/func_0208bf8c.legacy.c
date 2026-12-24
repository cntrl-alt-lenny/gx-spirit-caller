/* func_0208bf8c: 2-call helper, no args. Style A.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     bl    FX_InvAsync
 *     bl    FX_GetDivResult
 *     add   sp, sp, #0x4
 *     ldmia sp!, {lr}
 *     bx    lr
 */

#include <nitro/fx_div.h>

extern void FX_InvAsync(unsigned int);

int func_0208bf8c(unsigned int arg0) {
    FX_InvAsync(arg0);
    return FX_GetDivResult();
}

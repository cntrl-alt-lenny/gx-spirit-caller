/* func_0208bea4: 2-call helper, no args. Style A.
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

extern void FX_InvAsync(void);

void func_0208bea4(void) {
    FX_InvAsync();
    FX_GetDivResult();
}

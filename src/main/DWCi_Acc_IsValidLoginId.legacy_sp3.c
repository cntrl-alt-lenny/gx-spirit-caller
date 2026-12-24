/* DWCi_Acc_IsValidLoginId: returns 1 if DWCi_Acc_GetFlag_DataType(login) == 1 else 0.
 * sp3 signature.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     bl    DWCi_Acc_GetFlag_DataType
 *     cmp   r0, #0x1
 *     moveq r0, #0x1
 *     movne r0, #0x0
 *     add   sp, sp, #0x4
 *     ldmia sp!, {pc}
 */

#include <nitro/dwc_friend.h>

int DWCi_Acc_IsValidLoginId(const void *login) {
    return DWCi_Acc_GetFlag_DataType(login) == 1 ? 1 : 0;
}

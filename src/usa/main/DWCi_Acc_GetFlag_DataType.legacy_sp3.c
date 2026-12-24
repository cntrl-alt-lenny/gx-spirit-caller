/* DWCi_Acc_GetFlag_DataType: return DWCi_Acc_GetFlags(friendData) & 3. sp3 signature.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     bl    DWCi_Acc_GetFlags
 *     and   r0, r0, #0x3
 *     add   sp, sp, #0x4
 *     ldmia sp!, {pc}
 */

#include <nitro/dwc_friend.h>

extern unsigned int DWCi_Acc_GetFlags(const void *friendData);

int DWCi_Acc_GetFlag_DataType(const void *friendData) {
    return DWCi_Acc_GetFlags(friendData) & 3;
}

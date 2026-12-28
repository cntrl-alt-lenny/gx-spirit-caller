/* Dwc_ClearBuddyFlag: if DWCi_Acc_GetFlag_DataType(a0)==3, clear bit2 via
 * DWCi_Acc_SetFlags(a0, DWCi_Acc_GetFlags(a0) & ~4). The `&~K` form keeps the orig's
 * `mov r1,r0; bic` (DIRECT, not a temp — inverse of the `|K` form, cf. DWCi_SetBuddyFriendData). */
#include <nitro/dwc_friend.h>

extern unsigned int DWCi_Acc_GetFlags(const void *record);
extern int DWCi_Acc_SetFlags(void *record, int flags);
void Dwc_ClearBuddyFlag(void *a0){
    if (DWCi_Acc_GetFlag_DataType(a0) == 3)
        DWCi_Acc_SetFlags(a0, DWCi_Acc_GetFlags(a0) & ~4);
}

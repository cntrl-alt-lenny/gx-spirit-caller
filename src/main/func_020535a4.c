/* func_020535a4: if DWCi_Acc_GetFlag_DataType(a0)==3, clear bit2 via
 * DWCi_Acc_SetFlags(a0, DWCi_Acc_GetFlags(a0) & ~4). The `&~K` form keeps the orig's
 * `mov r1,r0; bic` (DIRECT, not a temp — inverse of the `|K` form, cf. DWCi_SetBuddyFriendData). */
#include <nitro/dwc_friend.h>

extern int DWCi_Acc_GetFlags(int);
extern int DWCi_Acc_SetFlags(int, int);
void func_020535a4(int a0){
    if (DWCi_Acc_GetFlag_DataType(a0) == 3)
        DWCi_Acc_SetFlags(a0, DWCi_Acc_GetFlags(a0) & ~4);
}

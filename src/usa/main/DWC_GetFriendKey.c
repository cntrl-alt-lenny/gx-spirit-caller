/* DWC_GetFriendKey: guarded long-long forward. If DWCi_Acc_GetFlag_DataType(a0) != 2 return 0;
 * else return DWCi_Acc_GetFriendKey(a0) (both r0:r1). */
#include <nitro/dwc_friend.h>

long long DWC_GetFriendKey(int a0){
    if (DWCi_Acc_GetFlag_DataType(a0) != 2) return 0;
    return DWCi_Acc_GetFriendKey(a0);
}

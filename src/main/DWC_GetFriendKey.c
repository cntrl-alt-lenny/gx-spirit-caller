#include <nitro/dwc_friend.h>

unsigned long long DWC_GetFriendKey(const void *friendData) {
    if (DWCi_Acc_GetFlag_DataType(friendData) != 2) {
        return 0;
    }
    return DWCi_Acc_GetFriendKey(friendData);
}

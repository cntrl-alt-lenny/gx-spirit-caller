#include <nitro/dwc_friend.h>

int DWC_IsValidFriendData(const void *friendData) {
    return DWCi_Acc_GetFlag_DataType(friendData) != 0 ? 1 : 0;
}

#include <nitro/dwc_friend.h>

extern unsigned int DWCi_Acc_GetFlags(const void *record);

int DWC_IsBuddyFriendData(const void *friendData) {
    int result;

    if (DWCi_Acc_GetFlag_DataType(friendData) == 3) {
        result = (DWCi_Acc_GetFlags(friendData) & 4) == 4;
    } else {
        result = 0;
    }
    return result;
}

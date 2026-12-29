#include "../game/dwc_account.h"
#include <nitro/dwc_friend.h>

void DWCi_SetBuddyFriendData(void *friendData) {
    if (DWCi_Acc_GetFlag_DataType(friendData) == 3) {
        int v = DWCi_Acc_GetFlags(friendData) | 4;

        DWCi_Acc_SetFlags(friendData, v);
    }
}

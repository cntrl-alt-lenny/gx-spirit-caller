/* Dwc_GetFriendDataType: DWCi_Acc_GetFlag_DataType under another name. */

#include "../game/dwc_account.h"
#include <nitro/dwc_friend.h>

int Dwc_GetFriendDataType(const void *friendData) {
    return DWCi_Acc_GetFlag_DataType(friendData);
}

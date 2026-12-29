#include "../game/dwc_account.h"
#include "../game/dwc_session.h"

#include <nitro/dwc_friend.h>

int DWC_IsEqualFriendData(void *left, void *right) {
    int leftType = DWCi_Acc_GetFlag_DataType(left);
    int rightType = DWCi_Acc_GetFlag_DataType(right);
    if (leftType != rightType) {
        return 0;
    }
    if (leftType == DWC_RECORD_PROFILE_ID) {
        return DWCi_Acc_GetGsProfileId(left) == DWCi_Acc_GetGsProfileId(right);
    } else if (leftType == DWC_RECORD_LOGIN_ID) {
        unsigned long long leftId = DWCi_Acc_GetUserId(left);
        unsigned long long rightId = DWCi_Acc_GetUserId(right);
        return (leftId == rightId) && (DWCi_Acc_GetPlayerId(left) == DWCi_Acc_GetPlayerId(right));
    } else if (leftType == DWC_RECORD_FRIEND_KEY) {
        unsigned long long leftKey = DWCi_Acc_GetFriendKey(left);
        unsigned long long rightKey = DWCi_Acc_GetFriendKey(right);
        return leftKey == rightKey;
    }
    return 0;
}

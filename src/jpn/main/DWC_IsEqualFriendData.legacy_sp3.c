#include <nitro/dwc_friend.h>

extern int DWCi_Acc_GetGsProfileId(void *friendData);
extern int DWCi_Acc_GetPlayerId(void *loginId);

int DWC_IsEqualFriendData(void *left, void *right) {
    int ta = DWCi_Acc_GetFlag_DataType(left);
    int tb = DWCi_Acc_GetFlag_DataType(right);
    if (ta != tb) {
        return 0;
    }
    if (ta == 3) {
        return DWCi_Acc_GetGsProfileId(left) == DWCi_Acc_GetGsProfileId(right);
    } else if (ta == 1) {
        long long v1 = DWCi_Acc_GetUserId(left);
        long long v2 = DWCi_Acc_GetUserId(right);
        return (v1 == v2) && (DWCi_Acc_GetPlayerId(left) == DWCi_Acc_GetPlayerId(right));
    } else if (ta == 2) {
        long long v1 = DWCi_Acc_GetFriendKey(left);
        long long v2 = DWCi_Acc_GetFriendKey(right);
        return v1 == v2;
    }
    return 0;
}

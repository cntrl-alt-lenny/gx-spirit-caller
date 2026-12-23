#include <nitro/dwc_friend.h>

extern int DWCi_Acc_GetGsProfileId(void *p);
extern int DWCi_Acc_GetPlayerId(void *p);

int DWC_IsEqualFriendData(void *a, void *b) {
    int ta = DWCi_Acc_GetFlag_DataType(a);
    int tb = DWCi_Acc_GetFlag_DataType(b);
    if (ta != tb) {
        return 0;
    }
    if (ta == 3) {
        return DWCi_Acc_GetGsProfileId(a) == DWCi_Acc_GetGsProfileId(b);
    } else if (ta == 1) {
        long long v1 = DWCi_Acc_GetUserId(a);
        long long v2 = DWCi_Acc_GetUserId(b);
        return (v1 == v2) && (DWCi_Acc_GetPlayerId(a) == DWCi_Acc_GetPlayerId(b));
    } else if (ta == 2) {
        long long v1 = DWCi_Acc_GetFriendKey(a);
        long long v2 = DWCi_Acc_GetFriendKey(b);
        return v1 == v2;
    }
    return 0;
}

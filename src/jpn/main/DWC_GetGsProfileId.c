#include <nitro/dwc_friend.h>
#include "../game/dwc_session.h"

extern int DWCi_Acc_GetGsProfileId(void *friendData);
extern int DWC_Acc_CheckFriendKey(unsigned long long id, int extra);
extern unsigned int DWC_Acc_FriendKeyToGsProfileId(unsigned long long key, int code);

int DWC_GetGsProfileId(DwcUserData *userData, DwcRecord *friendRecord) {
    unsigned long long id;

    switch (DWCi_Acc_GetFlag_DataType(friendRecord)) {
    case 2:
        id = DWCi_Acc_GetFriendKey(friendRecord);
        if (!DWC_Acc_CheckFriendKey(id, userData->gameCode)) {
            return 0;
        }
        return (int)DWC_Acc_FriendKeyToGsProfileId(id, userData->gameCode);
    case 3:
        return DWCi_Acc_GetGsProfileId(friendRecord);
    case 1:
        return -1;
    default:
        return 0;
    }
}

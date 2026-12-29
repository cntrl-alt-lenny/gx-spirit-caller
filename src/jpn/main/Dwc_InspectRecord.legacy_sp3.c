#include <nitro/dwc_friend.h>
#include "../game/dwc_session.h"

extern void Dwc_FormatFriendKey(unsigned long long key, void *text);
extern void DWCi_Acc_LoginIdToUserName(void *loginId, unsigned int gameCode, char *userName);

/* Turns a record into text, each kind its own way, in a buffer nobody reads; a profile ID is only
 * asked whether it is a buddy, and the answer is dropped. */
void Dwc_InspectRecord(DwcUserData *userData, DwcRecord *record) {
    char text[0x24];

    if (DWCi_Acc_GetFlag_DataType(record) == DWC_RECORD_PROFILE_ID) {
        DWC_IsBuddyFriendData(record);
        return;
    }
    if (DWCi_Acc_GetFlag_DataType(record) == DWC_RECORD_FRIEND_KEY) {
        Dwc_FormatFriendKey(DWCi_Acc_GetFriendKey(record), text);
        return;
    }
    if (DWCi_Acc_GetFlag_DataType(record) == DWC_RECORD_LOGIN_ID) {
        DWCi_Acc_LoginIdToUserName(record, userData->gameCode, text + 0xd);
    }
}

#include "../game/dwc_session.h"

extern void *DwcLogin_GetUserData(void);
extern int DWC_GetGsProfileId(DwcUserData *userData, DwcRecord *friendRecord);

int DwcFriends_GetFriendProfileId(int index) {
    DwcRecord *friends = gDwcFriends->friends;
    int result;
    if (friends == 0) return 0;
    result = DWC_GetGsProfileId(DwcLogin_GetUserData(), &friends[index]);
    if (result != 0 && result != -1) return result;
    return 0;
}

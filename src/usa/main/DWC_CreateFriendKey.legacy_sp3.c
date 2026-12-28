#include "../game/dwc_session.h"

extern unsigned long long DWC_Acc_CreateFriendKey(int profileId, unsigned int gameCode);

unsigned long long DWC_CreateFriendKey(DwcUserData *self) {
    unsigned long long result = 0;
    if (self->profileId != 0) {
        result = DWC_Acc_CreateFriendKey(self->profileId, self->gameCode);
    }
    return result;
}

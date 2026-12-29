#include "../game/dwc_account.h"
#include "../game/dwc_session.h"

unsigned long long DWC_CreateFriendKey(DwcUserData *self) {
    unsigned long long result = 0;
    if (self->profileId != 0) {
        result = DWC_Acc_CreateFriendKey(self->profileId, self->gameCode);
    }
    return result;
}

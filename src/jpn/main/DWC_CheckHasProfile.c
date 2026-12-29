#include "../game/dwc_account.h"
#include "../game/dwc_session.h"

int DWC_CheckHasProfile(DwcUserData *self) {
    if (DWCi_Acc_IsValidLoginId(&self->loginId) != 0) {
        if (self->profileId > 0) {
            return 1;
        }
    }
    return 0;
}

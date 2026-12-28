#include "../game/dwc_session.h"

extern int DWCi_Acc_IsValidLoginId(const DwcRecord *login);

int DWC_CheckHasProfile(DwcUserData *self) {
    if (DWCi_Acc_IsValidLoginId(&self->loginId) != 0) {
        if (self->profileId > 0) {
            return 1;
        }
    }
    return 0;
}

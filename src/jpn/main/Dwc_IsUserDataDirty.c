/* Dwc_IsUserDataDirty: minimal pass-through thunk to DWCi_Acc_IsDirty. */
#include "../game/dwc_account.h"
#include "../game/dwc_session.h"

struct DwcUserData;

int Dwc_IsUserDataDirty(DwcUserData *userData) {
    return DWCi_Acc_IsDirty(userData);
}

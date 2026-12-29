/* Dwc_ClearUserDataDirtyFlag: minimal pass-through thunk to DWCi_Acc_ClearDirty. */
#include "../game/dwc_account.h"
#include "../game/dwc_session.h"

struct DwcUserData;

void Dwc_ClearUserDataDirtyFlag(DwcUserData *userData) {
    DWCi_Acc_ClearDirty(userData);
}

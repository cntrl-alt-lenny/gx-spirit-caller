/* Dwc_ClearUserDataDirtyFlag: minimal pass-through thunk to DWCi_Acc_ClearDirty. */
#include "../game/dwc_session.h"

extern void DWCi_Acc_ClearDirty(void *obj);

void Dwc_ClearUserDataDirtyFlag(DwcUserData *userData) {
    DWCi_Acc_ClearDirty(userData);
}

/* Dwc_IsUserDataDirty: minimal pass-through thunk to DWCi_Acc_IsDirty. */
#include "../game/dwc_session.h"

extern int DWCi_Acc_IsDirty(void *p);

int Dwc_IsUserDataDirty(DwcUserData *userData) {
    return DWCi_Acc_IsDirty(userData);
}

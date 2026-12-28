/* Dwc_IsUserDataDirty: minimal pass-through thunk to DWCi_Acc_IsDirty. */
#include "../game/dwc_session.h"

struct DwcUserData;
extern int DWCi_Acc_IsDirty(struct DwcUserData *p);

int Dwc_IsUserDataDirty(DwcUserData *userData) {
    return DWCi_Acc_IsDirty(userData);
}

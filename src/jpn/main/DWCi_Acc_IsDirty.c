#include "../game/dwc_account.h"
#include "../game/dwc_session.h"

int DWCi_Acc_IsDirty(DwcUserData *p) {
    return (p->flags & 1) == 1;
}

#include "../game/dwc_account.h"
#include "../game/dwc_session.h"

/* DWCi_Acc_IsAuthentic: is the login ID at 0x10 a valid one? */

int DWCi_Acc_IsAuthentic(const void *p) {
    const DwcUserData *user = p;

    return DWCi_Acc_IsValidLoginId(&user->loginId);
}

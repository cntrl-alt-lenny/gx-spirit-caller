#include "../game/dwc_account.h"
#include "../game/dwc_session.h"

/* The account user name of a login id, for this game. */
void DWC_LoginIdToUserName(DwcUserData *userData, DwcRecord *loginId, char *out) {
    DWCi_Acc_LoginIdToUserName(loginId, userData->gameCode, out);
}

#include "../game/dwc_session.h"

extern void DWCi_Acc_LoginIdToUserName(void *loginId, unsigned int gameCode, char *userName);

/* The account user name of a login id, for this game. */
void DWC_LoginIdToUserName(DwcUserData *userData, DwcRecord *loginId, char *out) {
    DWCi_Acc_LoginIdToUserName(loginId, userData->gameCode, out);
}

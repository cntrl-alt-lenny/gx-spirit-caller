/* Dwc_CreateUserRecord: minimal pass-through thunk to DWCi_Acc_CreateUserData. */
#include "../game/dwc_account.h"
#include "../game/dwc_session.h"

void Dwc_CreateUserRecord(DwcUserData *userData, int gameCode) {
    DWCi_Acc_CreateUserData(userData, gameCode);
}

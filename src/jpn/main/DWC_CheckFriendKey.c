#include "../game/dwc_account.h"
#include "../game/dwc_session.h"

int DWC_CheckFriendKey(DwcUserData *p, unsigned long long key) {
    return DWC_Acc_CheckFriendKey(key, p->gameCode);
}

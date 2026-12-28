#include "../game/dwc_session.h"

extern int DWC_Acc_CheckFriendKey(unsigned long long id, int extra);

int DWC_CheckFriendKey(DwcUserData *p, unsigned long long key) {
    return DWC_Acc_CheckFriendKey(key, p->gameCode);
}

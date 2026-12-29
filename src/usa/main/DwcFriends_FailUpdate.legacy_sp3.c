#include "../game/dwc_friends.h"
#include "../game/dwc_session.h"

void DwcFriends_FailUpdate(int a, int b) {
    if (gDwcFriends == 0) {
        return;
    }
    if (a == 0) {
        return;
    }
    Dwc_SetError(a, b);
    if (gDwcFriends->state != DWC_FRIENDS_IDLE && gDwcFriends->state != DWC_FRIENDS_UPDATED) {
        gDwcFriends->updateCallback(a, gDwcFriends->isChanged, gDwcFriends->updateArg);
    }
    DwcFriends_ResetUpdate();
}

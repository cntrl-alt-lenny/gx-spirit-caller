#include "../game/dwc_friends.h"
#include "../game/dwc_session.h"

void DwcFriends_FinishUpdate(void) {
    gDwcFriends->updateCallback(0, gDwcFriends->isChanged, gDwcFriends->updateArg);
    gDwcFriends->state = DWC_FRIENDS_UPDATED;
}

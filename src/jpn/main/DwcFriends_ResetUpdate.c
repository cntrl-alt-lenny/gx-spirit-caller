/* Clear the update state only if the friends work area exists. */

#include "../game/dwc_friends.h"
#include "../game/dwc_session.h"

void DwcFriends_ResetUpdate(void) {
    if (gDwcFriends == 0) {
        return;
    }
    gDwcFriends->state = DWC_FRIENDS_IDLE;
    gDwcFriends->phase = DWC_UPDATE_START;
    gDwcFriends->doneParts = 0;
}

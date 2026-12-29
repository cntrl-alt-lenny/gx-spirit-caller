/* DwcFriends_DetachWork: clear global int. */

#include "../game/dwc_session.h"
#include "../game/dwc_friends.h"

void DwcFriends_DetachWork(void) {
    gDwcFriends = 0;
}

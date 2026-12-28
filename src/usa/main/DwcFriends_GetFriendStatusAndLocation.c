#include "../game/dwc_session.h"

/* DwcFriends_GetFriendStatus without the numbers of players. */
int DwcFriends_GetFriendStatusAndLocation(DwcRecord *friendRecord, char *location) {
    return DwcFriends_GetFriendStatus(friendRecord, 0, 0, location);
}

/* DwcFriends_DetachWork: clear global int. */

#include "../game/dwc_friends.h"

extern int gDwcFriends;
void DwcFriends_DetachWork(void) {
    gDwcFriends = 0;
}

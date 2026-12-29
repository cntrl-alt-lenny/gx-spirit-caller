/* DwcFriends_RequestBuddy: ask a player, through the presence server, to be a friend. */
#include "../game/buddy_profiles.h"
#include "../game/dwc_friends.h"
#include "../game/status_text.h"
#include "../game/dwc_session.h"

int DwcFriends_RequestBuddy(int profileId) {
    int result;

    result = Gp_RequestBuddy(gDwcFriends->gp, profileId, gDwcFriendsEmptyRequestReason);
    DwcFriends_CheckBuddyResult(result);
    return result;
}

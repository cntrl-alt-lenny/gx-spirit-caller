/* DwcFriends_RequestBuddy: ask a player, through the presence server, to be a friend. */
#include "../game/dwc_session.h"

extern unsigned int gDwcFriendsEmptyRequestReason[1];   /* the text for the player, a zero word: empty */

extern int Gp_RequestBuddy(GpConnection **gp, int profileId, char *text);
extern int DwcFriends_CheckBuddyResult(int result);

int DwcFriends_RequestBuddy(int profileId) {
    int result;

    result = Gp_RequestBuddy(gDwcFriends->gp, profileId, (char *)gDwcFriendsEmptyRequestReason);
    DwcFriends_CheckBuddyResult(result);
    return result;
}

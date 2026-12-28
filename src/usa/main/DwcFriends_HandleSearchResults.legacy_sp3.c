/* DwcFriends_HandleSearchResults: the presence server answered the search for a friend of whom only the login ID is
 * known. If one of the profiles found is a friend already, note that; if not, ask the player to be
 * one. Then the update goes on with the next friend. */
#include "../game/dwc_session.h"
#include <nitro/dwc_friend.h>

extern int DwcFriends_CheckBuddyResult(int result);
extern int DwcFriends_RequestBuddy(int profileId);
extern int DwcFriends_RemoveDuplicate(DwcRecord *friends, int friendIndex, int profileId);
extern void DwcFriends_NotifyFriendChange(int friendIndex);
extern int Dwc_GetFriendDataType(const void *friendRecord);
extern int Gp_GetBuddyIndex(GpConnection **gp, int profileId, int *index);

/* `arg` is the index of the friend. */
void DwcFriends_HandleSearchResults(GpConnection **gp, GpProfileSearchReply *reply, void *arg) {
    int friendIndex = (int)arg;
    int i;
    int buddyIndex;

    if (reply->result == 0 && reply->count != 0
        && Dwc_GetFriendDataType(&gDwcFriends->friends[friendIndex]) != DWC_RECORD_EMPTY) {
        if (gDwcFriends->state != DWC_FRIENDS_UPDATING) {
            return;
        }
        gDwcFriends->isChanged = 1;
        for (i = 0; i < reply->count; i++) {
            if (DwcFriends_RemoveDuplicate(gDwcFriends->friends, friendIndex, reply->matches[i].profileId)) {
                gDwcFriends->checkedCount++;
                gDwcFriends->phase = DWC_UPDATE_ADD_BUDDIES;
                reply->more = GP_SEARCH_COMPLETE;
                return;
            }
        }
        for (i = 0; i < reply->count; i++) {
            DwcFriends_CheckBuddyResult(
                Gp_GetBuddyIndex(gp, reply->matches[i].profileId, &buddyIndex));
            if (buddyIndex == -1) {
                DwcFriends_RequestBuddy(reply->matches[i].profileId);
            } else {
                DWC_SetGsProfileId(&gDwcFriends->friends[friendIndex],
                                   reply->matches[0].profileId);
                DWCi_SetBuddyFriendData(&gDwcFriends->friends[friendIndex]);
                DwcFriends_NotifyFriendChange(friendIndex);
                gDwcFriends->checkedCount++;
                gDwcFriends->phase = DWC_UPDATE_ADD_BUDDIES;
                reply->more = GP_SEARCH_COMPLETE;
                return;
            }
        }
        if (reply->more != GP_SEARCH_MORE) {
            gDwcFriends->checkedCount++;
            gDwcFriends->phase = DWC_UPDATE_ADD_BUDDIES;
        }
    } else {
        if (reply->result != 0) {
            if (DwcFriends_CheckBuddyResult(reply->result) != 0) {
                return;
            }
        } else {
            if (gDwcFriends->state != DWC_FRIENDS_UPDATING
                && Dwc_GetFriendDataType(&gDwcFriends->friends[friendIndex])
                       != DWC_RECORD_EMPTY) {
                return;
            }
            gDwcFriends->checkedCount++;
            gDwcFriends->phase = DWC_UPDATE_ADD_BUDDIES;
        }
    }
}

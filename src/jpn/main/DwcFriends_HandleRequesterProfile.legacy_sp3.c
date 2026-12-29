/* DwcFriends_HandleRequesterProfile: the profile of a player who asks this one to be a friend. If a saved friend has
 * this profile, accept and ask back; if not, forget the request. */
#include "../game/buddy_profiles.h"
#include "../game/dwc_account.h"
#include "../game/dwc_friends.h"
#include "../game/dwc_login.h"
#include "../game/dwc_session.h"
#include <nitro/dwc_friend.h>
#include <runtime/string_compare.h>

/* Gp_DiscardBuddyRequest  drops one request of the profile */

/* The record of the loop. The original keeps its offset beside the index. */
#define RECORD ((DwcRecord *)((char *)gDwcFriends->friends + offset))

void DwcFriends_HandleRequesterProfile(GpConnection **gp, GpProfileReply *profile, void *arg) {
    int isFound = 0;
    int i;
    int offset;
    int profileId;
    char userName[DWC_USER_NAME_SIZE];

    if (profile->result != 0) {
        return;
    }
    i = 0;
    if (gDwcFriends->friendCount > 0) {
        offset = 0;
        do {
            if (Dwc_GetFriendDataType(RECORD) == DWC_RECORD_LOGIN_ID) {
                DWC_LoginIdToUserName(DwcLogin_GetUserData(), RECORD, userName);
                if (strcmp((unsigned char *)userName, (unsigned char *)profile->lastName) == 0) {
                    Gp_AuthoriseBuddy(gp, profile->profileId);
                    DWC_SetGsProfileId(RECORD, profile->profileId);
                    isFound = 1;
                }
            } else if (Dwc_GetFriendDataType(RECORD) == DWC_RECORD_PROFILE_ID
                       || Dwc_GetFriendDataType(RECORD) == DWC_RECORD_FRIEND_KEY) {
                profileId = profile->profileId;
                if (profileId == DWC_GetGsProfileId(DwcLogin_GetUserData(), RECORD)) {
                    Gp_AuthoriseBuddy(gp, profileId);
                    isFound = 1;
                }
            }
            i++;
            offset += sizeof(DwcRecord);
        } while (i < gDwcFriends->friendCount);
    }
    if (isFound) {
        DwcFriends_RequestBuddy(profile->profileId);
    } else {
        Gp_DiscardBuddyRequest(gp, profile->profileId);
    }
}

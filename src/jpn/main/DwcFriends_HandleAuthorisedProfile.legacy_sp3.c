/* DwcFriends_HandleAuthorisedProfile: the profile of a player who accepted this one as a friend.
 * Mark the saved friends with this profile as accepted, and tell the game unless any saved friend
 * was marked before. */
#include "../game/dwc_account.h"
#include "../game/dwc_friends.h"
#include "../game/dwc_login.h"
#include "../game/dwc_session.h"
#include <nitro/dwc_friend.h>
#include <runtime/string_compare.h>

/* The record of the loop. The original keeps its offset beside the index. */
#define RECORD ((DwcRecord *)((char *)gDwcFriends->friends + offset))

void DwcFriends_HandleAuthorisedProfile(GpConnection **gp, GpProfileReply *profile, void *arg) {
    int i;
    int isFound = 0;
    int isNew = 1;
    int offset;
    int profileId;
    int friendIndex;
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
                    DWC_SetGsProfileId(RECORD, profile->profileId);
                    DWCi_SetBuddyFriendData(RECORD);
                    isFound = 1;
                }
            } else if (Dwc_GetFriendDataType(RECORD) == DWC_RECORD_PROFILE_ID
                       || Dwc_GetFriendDataType(RECORD) == DWC_RECORD_FRIEND_KEY) {
                if (DWC_IsBuddyFriendData(RECORD) == 1) {
                    isNew = 0;
                } else {
                    profileId = profile->profileId;
                    if (profileId == DWC_GetGsProfileId(DwcLogin_GetUserData(), RECORD)) {
                        DWC_SetGsProfileId(RECORD, profileId);
                        DWCi_SetBuddyFriendData(RECORD);
                        isFound = 1;
                    }
                }
            }
            i++;
            offset += sizeof(DwcRecord);
        } while (i < gDwcFriends->friendCount);
    }
    if (isFound == 0) {
        return;
    }
    friendIndex =
        DwcFriends_FindAndMergeDuplicates(gDwcFriends->friends, gDwcFriends->friendCount, profile->profileId);
    if (isNew) {
        DwcFriends_NotifyFriendChange(friendIndex);
    }
    gDwcFriends->isChanged = 1;
}
